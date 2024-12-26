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
#include "MSIMysticLight1565Controller.h"

class RGBController_MSIMysticLight1565 : public RGBController
{
public:
    RGBController_MSIMysticLight1565(MSIMysticLight1565Controller* controller_ptr);
    ~RGBController_MSIMysticLight1565();

    void        SetupZones();
    void        ResizeZone(int zone, int new_size);

    void        DeviceUpdateLEDs();
    void        UpdateZoneLEDs(int zone);
    void        UpdateSingleLED(int led);

    void        DeviceUpdateMode();

private:
    MSIMysticLight1565Controller*       controller;
    void        SetupModes();
    void        SetupMode
                (
                const std::string name,
                MSI_1565_MODE     mode,
                unsigned int      flags,
                MS_1565_ZONE      zone
                );
    void        SetupZonesMode
                (
                const std::string name,
                MSI_1565_MODE mod,
                unsigned int flags
                //MS_1565_ZONE zone
                );
};

#endif // RGBCONTROLLER_MSIMYSTICLIGHT1565_H
