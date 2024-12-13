/*---------------------------------------------------------*\
| RGBController_MSIMysticLight1565.h                        |
|                                                           |
|   Driver for MSI Mystic Light MS-1565 keyboard leds       |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#ifndef RGBCONTROLLER_MSIMYSTICLIGHT1565_H
#define RGBCONTROLLER_MSIMYSTICLIGHT1565_H


#include "RGBController.h"
#include "MSIMysticLight64Controller.h"

class RGBController_MSIMysticLight64 : public RGBController
{
public:
    RGBController_MSIMysticLight64(MSIMysticLight64Controller* controller_ptr);
    ~RGBController_MSIMysticLight64();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    MSIMysticLight64Controller*       controller;
    void        SetupModes();
    void        SetupMode
                (
                const char      *name,
                MSI_64_MODE      mode,
                unsigned int     flags
                );
};


#endif // RGBCONTROLLER_MSIMYSTICLIGHT1565_H
