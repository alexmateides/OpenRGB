#include "Detector.h"
#include "YKRGBController.h"
#include "RGBController.h"
#include "RGBController_YKRGB.h"
#include <hidapi.h>


/******************************************************************************************\
*                                                                                          *
*   DetectYKRGBControllers                                                                *
*                                                                                          *
*       Tests the USB address to see if a G035 RGB Controller exists there.               *
*                                                                                          *
\******************************************************************************************/

void DetectYKRGBControllers(hid_device_info* info, const std::string& name)
{
    hid_device* dev = hid_open_path(info->path);

    if(dev)
    {
        YKRGBController*     controller     = new YKRGBController(dev);
        RGBController_YKRGB* rgb_controller = new RGBController_YKRGB(controller);
        rgb_controller->name                = name;

        ResourceManager::get()->RegisterRGBController(rgb_controller);
    }
}

REGISTER_HID_DETECTOR("G035 RGB Controller V1.0", DetectYKRGBControllers, MY_DEVICE_VID, MY_DEVICE_PID); 