#pragma once

#include <string>
#include <vector>
#include "RGBController.h"
#include "hidapi.h"

/*-----------------------------------------------------*\
| G035 RGB Controller V1.0 USB VID/PID                   |
\*-----------------------------------------------------*/
#define MY_DEVICE_VID                    0x374A
#define MY_DEVICE_PID                    0xB101

class YKRGBController
{
private:
    hid_device*             dev;
    std::string             location;
    unsigned char           current_mode;
    unsigned char           current_speed;
    unsigned char           current_direction;
    unsigned char           current_brightness;

public:
    YKRGBController(hid_device* dev_handle);
    YKRGBController(hid_device* dev_handle, const std::string& loc);
    ~YKRGBController();

    void SetLEDs(unsigned char* colors);
    void SetMode(unsigned char mode, unsigned char speed);
    void SetMode(unsigned char mode, unsigned char speed, unsigned char direction, unsigned char brightness);
    void SetBrightness(unsigned char brightness_value);
    void SetDirection(unsigned char direction_value);

    std::string GetDeviceLocation();
    void            SetModeColor(unsigned char red, unsigned char green, unsigned char blue);
    void            SaveSettings();

    hid_device* GetDevice() { return dev; }
}; 