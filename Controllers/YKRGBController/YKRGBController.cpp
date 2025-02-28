#include <hidapi.h>
#include "YKRGBController.h"
#include <cstring>
#include "LogManager.h"

YKRGBController::YKRGBController(hid_device* dev_handle) :
    dev(dev_handle),
    location(""),
    current_mode(0),
    current_speed(0),
    current_direction(0),
    current_brightness(0)
{
}

YKRGBController::YKRGBController(hid_device* dev_handle, const std::string& loc) :
    dev(dev_handle),
    location(loc),
    current_mode(0),
    current_speed(0),
    current_direction(0),
    current_brightness(0)
{
}

YKRGBController::~YKRGBController()
{
    if(dev)
    {
        hid_close(dev);
    }
}

std::string YKRGBController::GetDeviceLocation()
{
    return location;
}

void YKRGBController::SetLEDs(unsigned char* colors)
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x04;    // Command byte - Set LED colors
        memcpy(&usb_buf[3], colors, 60);  // Copy color data
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
}

void YKRGBController::SetMode(unsigned char mode, unsigned char speed)
{
    // 保持现有的方向和亮度值
    SetMode(mode, speed, current_direction, current_brightness);
}

void YKRGBController::SetMode(unsigned char mode, unsigned char speed, unsigned char direction, unsigned char brightness)
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x02;    // Command byte
        usb_buf[3] = 0x04;    // Mode
        usb_buf[4] = speed;   // Speed value (第四字节是速度值)
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
    
    // 保存当前设置
    current_mode = mode;
    current_speed = speed;
    current_direction = direction;
    current_brightness = brightness;
}

void YKRGBController::SetModeColor(unsigned char red, unsigned char green, unsigned char blue)
{
    if(dev)
    {
        unsigned char color_buf[65];
        memset(color_buf, 0x00, sizeof(color_buf));
        
        color_buf[0] = 0x00;    // Report ID
        color_buf[1] = 0x5A;    // Start byte
        color_buf[2] = 0x03;    // Command byte - Set mode color
        color_buf[3] = red;
        color_buf[4] = green;
        color_buf[5] = blue;
        color_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, color_buf, 65);
    }
}

void YKRGBController::SetBrightness(unsigned char brightness_value)
{
    unsigned char usb_buf[65];
    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[0] = 0x00;    // Report ID
    usb_buf[1] = 0x5A;    // Start byte
    usb_buf[2] = 0x05;    // 尝试使用不同的命令字节
    usb_buf[3] = brightness_value;  // Brightness value
    usb_buf[64] = 0xA5;   // End byte

    LOG_DEBUG("[YKRGB] Setting brightness: %02X", brightness_value);
    int result = hid_write(dev, usb_buf, 65);
    LOG_DEBUG("[YKRGB] HID write result: %d", result);

    if(result == 65)
    {
        current_brightness = brightness_value;
    }
}

void YKRGBController::SetDirection(unsigned char direction_value)
{
    unsigned char usb_buf[65];
    memset(usb_buf, 0x00, sizeof(usb_buf));

    usb_buf[0] = 0x00;    // Report ID
    usb_buf[1] = 0x5A;    // Start byte
    usb_buf[2] = 0x06;    // 尝试使用不同的命令字节
    usb_buf[3] = direction_value;  // Direction value
    usb_buf[64] = 0xA5;   // End byte

    LOG_DEBUG("[YKRGB] Setting direction: %02X", direction_value);
    int result = hid_write(dev, usb_buf, 65);
    LOG_DEBUG("[YKRGB] HID write result: %d", result);

    if(result == 65)
    {
        current_direction = direction_value;
    }
}

void YKRGBController::SaveSettings()
{
    if(dev)
    {
        unsigned char usb_buf[65];
        memset(usb_buf, 0x00, sizeof(usb_buf));
        
        usb_buf[0] = 0x00;    // Report ID
        usb_buf[1] = 0x5A;    // Start byte
        usb_buf[2] = 0x07;    // Command byte - Save settings
        usb_buf[64] = 0xA5;   // End byte
        
        hid_write(dev, usb_buf, 65);
    }
}

