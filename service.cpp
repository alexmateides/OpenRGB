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
#include "windows.h"
#include "service.h"
#include "LogManager.h"

//#define SVC_LOG(...) do { printf(__VA_ARGS__); puts(""); } while(0)
#define SVC_LOG LOG_DEBUG

void WINAPI ServiceMain(DWORD dwArgc, LPTSTR *lpszArgv);
void ReportServiceStatus(DWORD dwCurrentState, DWORD dwWin32ExitCode, DWORD dwWaitHint);

static char                  service_name[]           = "OpenRGB";
static SERVICE_TABLE_ENTRY   service_dispatch_table[] = { { service_name, ServiceMain }, { NULL, NULL } };
static DWORD                 service_checkpoint       = 1;
static SERVICE_STATUS_HANDLE service_status_handle;
static SERVICE_STATUS        service_status;

static bool                  started_as_service;
static volatile bool         service_stop_requested;

#define PROGRESS_HACK
#ifdef PROGRESS_HACK
static int                   detection_pass;
static unsigned int          lastpercent = 101;
#endif

void PrintEnv()
{
    char* envblock, *p;
    envblock = GetEnvironmentStrings();
    for(p = envblock; *p; p += strlen(p) + 1)
    {
        SVC_LOG("%s", p);
    }
    FreeEnvironmentStrings(envblock);
}

bool IsService()
{
    return started_as_service;
}

bool IsServiceStopRequested()
{
    return service_stop_requested;
}

void ServiceStartupProgress(unsigned int percent)
{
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
    SVC_LOG("ReportServiceStatus(%lu, %lu, %lu), PID %lu Thread %lu",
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
        service_status.dwControlsAccepted = SERVICE_ACCEPT_STOP;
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

void WINAPI ServiceControlHandler(DWORD ctrl)
{
    SVC_LOG("ServiceControlHandler(%lu) called, PID %lu Thread %lu", ctrl, GetCurrentProcessId(), GetCurrentThreadId());
    switch(ctrl)
    {
    case SERVICE_CONTROL_STOP:
        ReportServiceStatus(SERVICE_STOP_PENDING, NO_ERROR, 10000);
        service_stop_requested = true;
        return;
    default:
        break;
    }
}

void WINAPI ServiceMain(DWORD dwArgc, LPTSTR *lpszArgv)
{
    //SVC_LOG("ServiceMain() called, PID %lu Thread %lu", GetCurrentProcessId(), GetCurrentThreadId());
    started_as_service = true;
    service_status_handle = RegisterServiceCtrlHandler(service_name, ServiceControlHandler);
    if(service_status_handle == 0)
    {
        //SVC_LOG("RegisterServiceCtrlHandler failed with error %lu", GetLastError());
        return;
    }
    service_status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    service_status.dwServiceSpecificExitCode = 0;
    ReportServiceStatus(SERVICE_START_PENDING, NO_ERROR, 3000);
    for(DWORD i = 0; i < dwArgc; i++)
    {
        //SVC_LOG("ServiceMain argv[%lu] = '%s'", i, lpszArgv[i]);
    }
    //PrintEnv();
    common_main(dwArgc, lpszArgv);
    ReportServiceStatus(SERVICE_STOPPED, NO_ERROR, 0);
}

int main(int argc, char* argv[])
{
    // this will call ServiceMain() if we are started as a service
    if(StartServiceCtrlDispatcher(service_dispatch_table))
    {
        SVC_LOG("StartServiceCtrlDispatcher returned 0, we were invoked as a service, PID %lu Thread %lu",
                GetCurrentProcessId(), GetCurrentThreadId());
        for(int i = 0; i < argc; i++)
        {
            SVC_LOG("main argv[%d] = '%s'", i, argv[i]);
        }
        PrintEnv();
        return EXIT_SUCCESS;
    }
    DWORD lasterror = GetLastError();
    if(lasterror != ERROR_FAILED_SERVICE_CONTROLLER_CONNECT)
    {
        //SVC_LOG("StartServiceCtrlDispatcher error code %lu != %lu (ERROR_FAILED_SERVICE_CONTROLLER_CONNECT), exiting", lasterror, ERROR_FAILED_SERVICE_CONTROLLER_CONNECT);
        return EXIT_FAILURE;
    }
    //SVC_LOG("StartServiceCtrlDispatcher error code %lu == %lu (ERROR_FAILED_SERVICE_CONTROLLER_CONNECT), normal startup.\n", lasterror, ERROR_FAILED_SERVICE_CONTROLLER_CONNECT);
    started_as_service = false;
    return common_main(argc, argv);
}
