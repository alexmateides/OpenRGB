/*---------------------------------------------------------*\
| service.cpp                                               |
|                                                           |
|   Entry point for the OpenRGB application on Windows      |
|   Differentiate between service and application startup   |
|   Housekeeping for Windows service management             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <thread>

#include "cli.h"
#include "startup.h"
#include "LogManager.h"
#include "NetworkServer.h"
#include "ResourceManager.h"

using namespace std::chrono_literals;

int common_main(int argc, char* argv[], unsigned int ret_flags);

void WINAPI ServiceMain(DWORD dwArgc, LPTSTR *lpszArgv);
void ReportServiceStatus(DWORD dwCurrentState, DWORD dwWin32ExitCode, DWORD dwWaitHint);

static char                  service_name[]           = "OpenRGB";
static SERVICE_TABLE_ENTRY   service_dispatch_table[] = { { service_name, ServiceMain }, { NULL, NULL } };
static DWORD                 service_checkpoint       = 1;
static SERVICE_STATUS_HANDLE service_status_handle;
static SERVICE_STATUS        service_status;

static bool                  started_as_service;
static volatile bool         service_stop_requested;
static bool                  service_progress_callback_registered;

#define PROGRESS_HACK
#ifdef PROGRESS_HACK
static int                   detection_pass;
static unsigned int          lastpercent = 101;
#endif

/*bool IsService()
{
    return started_as_service;
}

bool IsServiceStopRequested()
{
    return service_stop_requested;
}*/

void ServiceStartupProgress(void*)
{
    unsigned int percent = ResourceManager::get()->GetDetectionPercent();
    unsigned int estimate;

    percent = std::clamp(percent, 0u, 100u);
    LOG_DEBUG("ServiceStartupProgress before %u, pass %d", percent, detection_pass);
#ifdef PROGRESS_HACK
    if(lastpercent > percent)
    {
        detection_pass += 1;
    }
    lastpercent = percent;
    switch(detection_pass)
    {
    case 0:
        percent = 0;
        break;
    case 1:
        percent = percent * 4 / 5;
        break;
    case 2:
        percent = percent / 5 + 80;
        break;
    default:
        percent = 100;
    }
#endif
    estimate = (100 - percent) / 5 + 10;
    LOG_DEBUG("ServiceStartupProgress before %u, pass %d, estimate %u", percent, detection_pass, estimate);
    ReportServiceStatus(SERVICE_START_PENDING, NO_ERROR, estimate * 1000);
}

void ServiceStartupFinished()
{
    ReportServiceStatus(SERVICE_RUNNING, NO_ERROR, 0);
}

void ReportServiceStatus(DWORD dwCurrentState, DWORD dwWin32ExitCode, DWORD dwWaitHint)
{
    LOG_TRACE("ReportServiceStatus(%lu, %lu, %lu), PID %lu Thread %lu",
            dwCurrentState, dwWin32ExitCode, dwWaitHint, GetCurrentProcessId(), GetCurrentThreadId());
    service_status.dwCurrentState     = dwCurrentState;
    service_status.dwWin32ExitCode    = dwWin32ExitCode;
    service_status.dwWaitHint         = dwWaitHint;
    switch(dwCurrentState)
    {
    case SERVICE_START_PENDING:
    case SERVICE_STOP_PENDING:
        service_status.dwControlsAccepted = 0;
        break;
    default:
        service_status.dwControlsAccepted =
            SERVICE_ACCEPT_STOP         |
            SERVICE_ACCEPT_PRESHUTDOWN  |
            // SERVICE_ACCEPT_POWEREVENT   |
            0;
        break;
    }
    switch(dwCurrentState)
    {
    case SERVICE_RUNNING:
    case SERVICE_STOPPED:
        service_status.dwCheckPoint = 0;
        break;
    default:
        service_status.dwCheckPoint = service_checkpoint;
        service_checkpoint += 1;
        break;
    }
    SetServiceStatus(service_status_handle, &service_status);
}

DWORD WINAPI ServiceControlHandler(DWORD dwControl, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext)
{
    DWORD retval = NO_ERROR;
    LOG_TRACE("ServiceControlHandler(%lu) called, PID %lu Thread %lu", dwControl, GetCurrentProcessId(), GetCurrentThreadId());
    switch(dwControl)
    {
    // case SERVICE_CONTROL_POWEREVENT: // TODO
    case SERVICE_CONTROL_INTERROGATE:
        break;
    case SERVICE_CONTROL_STOP:
    case SERVICE_CONTROL_PRESHUTDOWN:
        ReportServiceStatus(SERVICE_STOP_PENDING, NO_ERROR, 10000);
        service_stop_requested = true;
        break;
    default:
        retval = ERROR_CALL_NOT_IMPLEMENTED;
        break;
    }
    return retval;
}

void LogEvent(const char *fmt, ...)
{
    va_list args1;
    va_start(args1, fmt);
    va_list args2;
    va_copy(args2, args1);
    int len = vsnprintf(NULL, 0, fmt, args1);
    char *buf = (char*)malloc(len + 1);
    va_end(args1);
    vsnprintf(buf, len + 1, fmt, args2);
    va_end(args2);

    HANDLE event_source = RegisterEventSource(NULL, service_name);
    if(event_source)
    {
        LPCSTR strings[2] = { service_name, buf };
        ReportEvent(
            event_source,
            EVENTLOG_ERROR_TYPE,
            0,
            1, // error #
            NULL,
            2,
            0,
            strings,
            NULL);
        DeregisterEventSource(event_source);
    }
    else
    {
        // No console, no logmanager, no eventlog, no more ideas. Sometimes it's OK to give up.
    }
    free(buf);
}

void WINAPI ServiceMain(DWORD dwArgc, LPTSTR *lpszArgv)
{
    started_as_service = true;
    service_status_handle = RegisterServiceCtrlHandlerEx(service_name, ServiceControlHandler, NULL);
    if(service_status_handle == 0)
    {
        //SVC_LOG("RegisterServiceCtrlHandler failed with error %lu", GetLastError());
        return;
    }
    service_status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    service_status.dwServiceSpecificExitCode = 0;
    ReportServiceStatus(SERVICE_START_PENDING, NO_ERROR, 30000);

    /*---------------------------------------------------------------------*\
    | Code that needs to be run at startup when we are started as a service |
    | and not as an app goes here.                                          |
    \*---------------------------------------------------------------------*/
    common_main(dwArgc, lpszArgv, RET_FLAG_START_SERVER | RET_FLAG_NO_AUTO_CONNECT);

    ReportServiceStatus(SERVICE_STOPPED, NO_ERROR, 0);
}

int main(int argc, char* argv[])
{
    started_as_service = false;
    // this will call ServiceMain() if we are started as a service
    bool sscd = StartServiceCtrlDispatcher(service_dispatch_table);
    if(sscd || started_as_service)
    {
        //SVC_LOG("StartServiceCtrlDispatcher returned %s, ServiceMain has%s been reached.",
                //sscd ? "true" : "false", started_as_service ? "" : " NOT");
        return sscd ? EXIT_SUCCESS : EXIT_FAILURE;
    }
    DWORD lasterror = GetLastError();
    if(lasterror != ERROR_FAILED_SERVICE_CONTROLLER_CONNECT)
    {
        //SVC_LOG("StartServiceCtrlDispatcher error code %lu != %lu (ERROR_FAILED_SERVICE_CONTROLLER_CONNECT), exiting", lasterror, ERROR_FAILED_SERVICE_CONTROLLER_CONNECT);
        return EXIT_FAILURE;
    }
    // SVC_LOG("StartServiceCtrlDispatcher error code %lu == %lu (ERROR_FAILED_SERVICE_CONTROLLER_CONNECT), normal startup.\n", lasterror, ERROR_FAILED_SERVICE_CONTROLLER_CONNECT);

    /*--------------------------------------------------------------------*\
    | Code that needs to be run at startup when we are started as an app   |
    | and not as a service goes here.                                      |
    \*--------------------------------------------------------------------*/

    /*---------------------------------------------------------*\
    | Attach console output                                     |
    \*---------------------------------------------------------*/
    if(AttachConsole(ATTACH_PARENT_PROCESS))
    {
        /*---------------------------------------------------------*\
        | We are running under some terminal context; otherwise     |
        | leave the GUI and CRT alone                               |
        \*---------------------------------------------------------*/
        freopen("CONIN$",  "r", stdin);
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }
    return common_main(argc, argv, cli_pre_detection(argc, argv));
}

/******************************************************************************************\
*                                                                                          *
*   InitializeTimerResolution (Win32)                                                      *
*                                                                                          *
*       On Windows, the default timer resolution is 15.6ms.  For higher accuracy delays,   *
*       the timer resolution should be set to a shorter interval.  The shortest interval   *
*       that can be set is 0.5ms.                                                          *
*                                                                                          *
*   TODO this behaves differently under different Windows versions, doesn't do much good   *
*   on Windows 11 when OpenRGB isn't running in the foreground. Investigate if it can be   *
*   replaced by something better, maybe Multimedia Class Scheduler Service?                *
*                                                                                          *
\******************************************************************************************/

//typedef unsigned int NTSTATUS;
//typedef NTSTATUS (*NTSETTIMERRESOLUTION)(ULONG DesiredResolution, BOOLEAN SetResolution, PULONG CurrentResolution);

void InitializeTimerResolution()
{
    typedef unsigned int (*NTSETTIMERRESOLUTION)(ULONG DesiredResolution, BOOLEAN SetResolution, PULONG CurrentResolution);
    NTSETTIMERRESOLUTION NtSetTimerResolution;
    HMODULE              NtDllHandle;
    ULONG                CurrentResolution;

    NtDllHandle = LoadLibrary("ntdll.dll");

    NtSetTimerResolution = (NTSETTIMERRESOLUTION)GetProcAddress(NtDllHandle, "NtSetTimerResolution");

    NtSetTimerResolution(5000, TRUE, &CurrentResolution);
}

void InitializeTimerResolutionThreadFunction()
{
    while(1)
    {
        InitializeTimerResolution();

        std::this_thread::sleep_for(500ms);
    }
}

void StartTimerResolutionThread()
{
    /*---------------------------------------------------------*\
    | Windows only - Start timer resolution correction thread   |
    \*---------------------------------------------------------*/
    std::thread * InitializeTimerResolutionThread;
    InitializeTimerResolutionThread = new std::thread(InitializeTimerResolutionThreadFunction);
    InitializeTimerResolutionThread->detach();
}

void WaitWhileServerOnline(NetworkServer* srv)
{
    if(service_progress_callback_registered)
    {
        service_progress_callback_registered = false;
        ResourceManager::get()->UnregisterDetectionProgressCallback(ServiceStartupProgress, NULL);
    }
    if(started_as_service)
    {
        ServiceStartupFinished();
    }
    while(srv->GetOnline())
    {
        std::this_thread::sleep_for(1s);
        if(service_stop_requested)
        {
            srv->StopServer();
        }
    };
}

int common_main(int argc, char* argv[], unsigned int ret_flags)
{
    StartTimerResolutionThread();
    ResourceManager::get()->Initialize(
        !(ret_flags & RET_FLAG_NO_AUTO_CONNECT),
        !(ret_flags & RET_FLAG_NO_DETECT),
        ret_flags & RET_FLAG_START_SERVER,
        ret_flags & RET_FLAG_CLI_POST_DETECTION);
    if(started_as_service)
    {
        ResourceManager::get()->RegisterDetectionProgressCallback(ServiceStartupProgress, NULL);
        service_progress_callback_registered = true;
    }

    int exitval = startup(argc, argv, ret_flags);

    NetworkServer* server = ResourceManager::get()->GetServer();
    WaitWhileServerOnline(server);
    if(service_progress_callback_registered)
    {
        service_progress_callback_registered = false;
        ResourceManager::get()->UnregisterDetectionProgressCallback(ServiceStartupProgress, NULL);
    }
    ResourceManager::get()->Cleanup();
    LOG_TRACE("OpenRGB finishing with exit code %d", exitval);
    return exitval;
}
