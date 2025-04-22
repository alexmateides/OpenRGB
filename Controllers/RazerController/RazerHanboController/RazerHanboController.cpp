/*---------------------------------------------------------*\
| RazerHanboController.cpp                                  |
|                                                           |
|   Driver for Razer Hanbo devices                          |
|                                                           |
|   Joseph East (dripsnek)                      12 Apr 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <string.h>
#include "RazerHanboController.h"
#include "RazerDevices.h"

using namespace std::chrono_literals;

RazerHanboController::RazerHanboController(hid_device* dev_handle, const char* path, unsigned short pid, std::string dev_name)
{
    dev             = dev_handle;
    dev_pid         = pid;
    location        = path;
    name            = dev_name;
    device_index    = 0;


    for (unsigned int i = 0; i < RAZER_NUM_DEVICES; i++)
    {
        if (device_list[i]->pid == dev_pid)
        {
            device_index = i;
        }
    }

    GetFirmware();
    SetDirectMode();
}

RazerHanboController::~RazerHanboController()
{
    hid_close(dev);
}

std::string RazerHanboController::GetName()
{
    return(name);
}

unsigned int RazerHanboController::GetDeviceIndex()
{
    return(device_index);
}

device_type RazerHanboController::GetDeviceType()
{
    return(device_list[device_index]->type);
}

std::string RazerHanboController::GetDeviceLocation()
{
    return("HID: " + location);
}

std::string RazerHanboController::GetFirmwareString()
{
    return firmware_version;
}

std::string RazerHanboController::GetSerialString()
{
    return serial_string;
}

void RazerHanboController::SetModeOff()
{
    SetDirectMode();
}

void RazerHanboController::SetModeSpectrumCycle()
{
    razer_hanbo_report new_report;
    razer_hanbo_report response_report;
    memset(&new_report, 0, sizeof(razer_hanbo_report));
    memset(&response_report, 0, sizeof(razer_hanbo_report));

    new_report.report_id = 0x82;
    new_report.arguments[0] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);

    new_report.report_id = 0x80;
    new_report.arguments[0] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);

    new_report.report_id = 0x80;
    new_report.arguments[0] = 0x01;
    new_report.arguments[1] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);
}

void RazerHanboController::SetDirectMode()
{
    razer_hanbo_report new_report;
    razer_hanbo_report response_report;
    memset(&new_report, 0, sizeof(razer_hanbo_report));
    memset(&response_report, 0, sizeof(razer_hanbo_report));

    new_report.report_id = 0x82;
    new_report.arguments[0] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);

    new_report.report_id = 0x80;
    new_report.arguments[0] = 0x01;
    new_report.arguments[1] = 0x00;
    new_report.arguments[2] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);

    new_report.report_id = 0x80;
    new_report.arguments[0] = 0x01;
    new_report.arguments[1] = 0x01;
    new_report.arguments[2] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);

    memset(&new_report, 0, sizeof(razer_hanbo_report));
    new_report.report_id = 0x82;
    new_report.arguments[0] = 0x01;
    UsbSend(&new_report);
    UsbReceive(&response_report);
}

/*--------------------------------------------*\
| The Hanbo allows for individual brightness   |
| of the pumpcap and fans. OpenRGB only has    |
| a single brightness slider. Whilst this      |
| function can support indiviudal settings,    |
| most of the time they will be invoked with   |
| identical values                             |
\*--------------------------------------------*/
void RazerHanboController::SetBrightness(int zone, unsigned int brightness)
{
    razer_hanbo_report new_report;
    razer_hanbo_report response_report;
    memset(&new_report, 0, sizeof(razer_hanbo_report));
    memset(&response_report, 0, sizeof(razer_hanbo_report));
    new_report.report_id = 0x70;
    new_report.arguments[0] = 0x01;
    new_report.arguments[1] = 0x00;
    if (zone > PUMP)
        new_report.arguments[1] = 0x01;
    new_report.arguments[2] = brightness & 0xFF;
    UsbSend(&new_report);
    UsbReceive(&response_report);
}

void RazerHanboController::SetZoneLeds(int zone_idx, const zone& input_zone)
{
    razer_hanbo_report new_report;
    razer_hanbo_report response_report;
    memset(&new_report, 0, sizeof(razer_hanbo_report));
    memset(&response_report, 0, sizeof(razer_hanbo_report));
    std::string header;
    unsigned int j = 0;

    new_report.report_id = 0x32;
    if (zone_idx > PUMP)
        new_report.report_id = 0x40;
    header = "0107000000000" + std::to_string(zone_idx);

    for (unsigned int i = 0; i < header.length(); i += 2)
    {
        std::string byteString = header.substr(i, 2);
        char byte = (char) strtol(byteString.c_str(), NULL, 16);
        new_report.arguments[j] = byte;
        j++;
    }

    /*--------------------------------------------*\
    | Color format is GRB                          |
    \*--------------------------------------------*/
    for (unsigned int i = 0; i < input_zone.leds_count; i++)
    {
        new_report.arguments[j] = RGBGetGValue(input_zone.colors[i]);
        j++;
        new_report.arguments[j] = RGBGetRValue(input_zone.colors[i]);
        j++;
        new_report.arguments[j] = RGBGetBValue(input_zone.colors[i]);
        j++;
    }
    /*--------------------------------------------*\
    | Writing RGB values does not generate ack     |
    | reports from the cooler. Add a gap between   |
    | transactions to not overwhelm it.            |
    \*--------------------------------------------*/
    UsbSend(&new_report);
    std::this_thread::sleep_for(2ms);
}

/*---------------------------------------------------------------------------------*\
| Get functions (request information from device)                                   |
\*---------------------------------------------------------------------------------*/

void RazerHanboController::GetFirmware()
{

    razer_hanbo_report new_report;
    memset(&new_report, 0, sizeof(razer_hanbo_report));
    new_report.report_id = 0x01;
    new_report.arguments[0] = 0x01;

    razer_hanbo_report response_report;
    memset(&response_report, 0, sizeof(razer_hanbo_report));
    UsbSend(&new_report);

    /*---------------------------------------*\
    | Hanbo sends firmware reports twice      |
    \*---------------------------------------*/
    UsbReceive(&response_report);
    UsbReceive(&response_report);

    if(response_report.report_id == 0x02)
    {
        std::string ret_serial(response_report.arguments+1, response_report.arguments+16);
        serial_string = ret_serial;

        std::vector<unsigned char> firmware_ret(response_report.arguments+28, response_report.arguments+30);
        char major = firmware_ret[0];
        char minor = firmware_ret[1] >> 4 & 0x0F;
        char patch = firmware_ret[1] & 0x0F;
        char ver[7];
        snprintf(ver, sizeof(ver), "V%d.%d.%d", major, minor, patch);
        firmware_version = std::string(ver);

    }
}

/*---------------------------------------------------------------------------------*\
| USB transfer functions                                                            |
\*---------------------------------------------------------------------------------*/

int RazerHanboController::UsbReceive(razer_hanbo_report* report)
{
    return hid_read_timeout(dev, (unsigned char*)report, sizeof(*report),2);
}

int RazerHanboController::UsbSend(razer_hanbo_report* report)
{
    return hid_write(dev, (unsigned char*)report, sizeof(*report));
}
