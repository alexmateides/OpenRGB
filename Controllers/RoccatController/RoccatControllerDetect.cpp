/*---------------------------------------------------------*\
| RoccatControllerDetect.cpp                                |
|                                                           |
|   Detector for Roccat devices                             |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "HidDetector.h"
#include "Detector.h"
#include "RoccatBurstController.h"
#include "RoccatBurstProAirController.h"
#include "RoccatKoneAimoController.h"
#include "RoccatKoneProController.h"
#include "RoccatKoneProAirController.h"
#include "RoccatKoneXPController.h"
#include "RoccatSenseAimoController.h"
#include "RoccatVulcanKeyboardController.h"
#include "RoccatKovaController.h"
#include "RoccatEloController.h"
#include "RGBController_RoccatBurst.h"
#include "RGBController_RoccatBurstProAir.h"
#include "RGBController_RoccatHordeAimo.h"
#include "RGBController_RoccatKoneAimo.h"
#include "RGBController_RoccatKonePro.h"
#include "RGBController_RoccatKoneProAir.h"
#include "RGBController_RoccatKoneXP.h"
#include "RGBController_RoccatSenseAimo.h"
#include "RGBController_RoccatVulcanKeyboard.h"
#include "RGBController_RoccatKova.h"
#include "RGBController_RoccatElo.h"
#include <unordered_set>

#define ROCCAT_VID                  0x1E7D
#define TURTLE_BEACH_VID            0x10F5

/*--------------------------------------------------------------------------------*\
|  KEYBOARDS                                                                       |
|  RoccatVulcanKeyboardController PIDs defined in RoccatVulcanKeyboardController.h |
\*--------------------------------------------------------------------------------*/
#define ROCCAT_HORDE_AIMO_PID       0x303E

/*-----------------------------------------------------------------*\
|  MICE                                                             |
\*-----------------------------------------------------------------*/
#define ROCCAT_BURST_CORE_PID           0x2DE6
#define ROCCAT_BURST_PRO_PID            0x2DE1
#define ROCCAT_BURST_PRO_AIR_PID        0x2CA6
#define ROCCAT_KONE_AIMO_PID            0x2E27
#define ROCCAT_KONE_AIMO_16K_PID        0x2E2C
#define ROCCAT_KONE_PRO_PID             0x2C88
#define ROCCAT_KONE_PRO_AIR_PID         0x2C8E
#define ROCCAT_KONE_PRO_AIR_WIRED_PID   0x2C92
#define ROCCAT_KONE_XP_PID              0x2C8B
#define ROCCAT_KOVA_PID                 0x2CEE

/*-----------------------------------------------------------------*\
| MOUSEMATS                                                         |
\*-----------------------------------------------------------------*/
#define ROCCAT_SENSE_AIMO_MID_PID   0x343A
#define ROCCAT_SENSE_AIMO_XXL_PID   0x343B

/*-----------------------------------------------------------------*\
| HEADSETS                                                          |
\*-----------------------------------------------------------------*/
#define ROCCAT_ELO_PID              0x3A34

GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatMouseControllers, RoccatKoneAimoController, RGBController_RoccatKoneAimo)

/*---------------------------------------------------------------------------------*\
| Tracks the paths used in DetectRoccatVulcanKeyboardControllers so multiple Roccat |
| devices can be detected without all controlling the same device.                  |
\*---------------------------------------------------------------------------------*/
static std::unordered_set<std::string> used_paths;

/*--------------------------------------------------------------------------------*\
| Removes all entries in used_paths so device discovery does not skip any of them. |
\*--------------------------------------------------------------------------------*/
void ResetRoccatVulcanKeyboardControllersPaths()
{
    used_paths.clear();
}

static Controllers DetectRoccatVulcanKeyboardControllers(hid_device_info* info, const std::string& /*name*/)
{
    /*-------------------------------------------------------------------------------------------------*\
    | Create a local copy of the HID enumerations for the Roccat Vulcan Keyboard VID/PID and iterate    |
    | through it.  This prevents detection from failing if interface 1 comes before interface 0 in the  |
    | main info list.                                                                                   |
    \*-------------------------------------------------------------------------------------------------*/
    Controllers result;
    hid_device* dev_ctrl       = nullptr;
    hid_device* dev_led        = nullptr;
    hid_device_info* info_full = hid_enumerate(info->vendor_id, info->product_id);
    hid_device_info* info_temp = info_full;
    /*--------------------------------------------------------------------------------------------*\
    | Keep track of paths so they can be added to used_paths only if both interfaces can be found. |
    \*--------------------------------------------------------------------------------------------*/
    std::string dev_ctrl_path;
    std::string dev_led_path;

    int dev_led_page;
    int dev_ctrl_page;

    switch (info->product_id)
    {
        case ROCCAT_VULCAN_PRO_PID:
        case ROCCAT_PYRO_PID:
        case ROCCAT_MAGMA_PID:
        case ROCCAT_MAGMA_MINI_PID:
        case ROCCAT_VULCAN_II_PID:
        case TURTLE_BEACH_VULCAN_II_PID:
            dev_led_page   = 0xFF00;
            dev_ctrl_page  = 0xFF01;
            break;
        default:
            dev_led_page   = 0x0001;
            dev_ctrl_page  = 0x000B;
            break;
    }

    while(info_temp)
    {
        /*----------------------------------------------------------------------------------------*\
        | Check for paths used on an already registered Roccat Vulcan Keyboard controller to avoid |
        | registering multiple controllers that refer to the same physical hardware.               |
        \*----------------------------------------------------------------------------------------*/
        if(info_temp->vendor_id             == info->vendor_id
        && info_temp->product_id            == info->product_id
        && used_paths.find(info_temp->path) == used_paths.end() )
        {
            if(info_temp->interface_number == 1 && info_temp->usage_page == dev_ctrl_page)
            {
                dev_ctrl      = hid_open_path(info_temp->path);
                dev_ctrl_path = info_temp->path;
            }
            else if(info_temp->interface_number == 3 && info_temp->usage_page == dev_led_page)
            {
                dev_led      = hid_open_path(info_temp->path);
                dev_led_path = info_temp->path;
            }
        }
        if(dev_ctrl && dev_led)
        {
            break;
        }
        info_temp = info_temp->next;
    }

    hid_free_enumeration(info_full);

    if(dev_ctrl && dev_led)
    {
        RoccatVulcanKeyboardController *     controller     = new RoccatVulcanKeyboardController(dev_ctrl, dev_led, info->path, info->product_id);
        RGBController_RoccatVulcanKeyboard * rgb_controller = new RGBController_RoccatVulcanKeyboard(controller);
        result.push_back(rgb_controller);
        used_paths.insert(dev_led_path);
    }
    else
    {
        // Not all of them could be opened, do some cleanup
        hid_close(dev_ctrl);
        hid_close(dev_led);
    }
    return result;
}

GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatHordeAimoKeyboardControllers, RoccatHordeAimoController,   RGBController_RoccatHordeAimo)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatBurstCoreControllers,         RoccatBurstController,       RGBController_RoccatBurstCore)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatBurstProControllers,          RoccatBurstController,       RGBController_RoccatBurstPro)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatBurstProAirControllers,       RoccatBurstProAirController, RGBController_RoccatBurstProAir)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatKoneProControllers,           RoccatKoneProController,     RGBController_RoccatKonePro)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatKoneProAirControllers,        RoccatKoneProAirController,  RGBController_RoccatKoneProAir)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatKoneXPControllers,            RoccatKoneXPController,      RGBController_RoccatKoneXP)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatKovaControllers,              RoccatKovaController,        RGBController_RoccatKova)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatEloControllers,               RoccatEloController,         RGBController_RoccatElo)
GENERIC_HOTPLUGGABLE_DETECTOR(DetectRoccatSenseAimoControllers,         RoccatSenseAimoController,   RGBController_RoccatSenseAimo)

REGISTER_PRE_DETECTION_HOOK(ResetRoccatVulcanKeyboardControllersPaths);

/*-----------------------------------------------------------------*\
|  KEYBOARDS                                                        |
\*-----------------------------------------------------------------*/
REGISTER_HID_DETECTOR_IPU("Roccat Horde Aimo",              DetectRoccatHordeAimoKeyboardControllers,   ROCCAT_VID, ROCCAT_HORDE_AIMO_PID,                  1, 0x0B,    0 );

REGISTER_HID_DETECTOR_IP ("Roccat Magma",                   DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_MAGMA_PID,                       1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Roccat Magma Mini",              DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_MAGMA_MINI_PID,                  1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Roccat Pyro",                    DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_PYRO_PID,                        1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Roccat Vulcan 100 Aimo",         DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_VULCAN_100_AIMO_PID,             1,          11);
REGISTER_HID_DETECTOR_IP ("Roccat Vulcan 120-Series Aimo",  DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_VULCAN_120_AIMO_PID,             1,          11);
REGISTER_HID_DETECTOR_IP ("Roccat Vulcan TKL",              DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_VULCAN_TKL_PID,                  1,          11);
REGISTER_HID_DETECTOR_IP ("Roccat Vulcan Pro",              DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_VULCAN_PRO_PID,                  1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Roccat Vulcan II",               DetectRoccatVulcanKeyboardControllers,      ROCCAT_VID, ROCCAT_VULCAN_II_PID,                   1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Turtle Beach Vulcan II",         DetectRoccatVulcanKeyboardControllers,      TURTLE_BEACH_VID, TURTLE_BEACH_VULCAN_II_PID,       1,          0xFF01);
REGISTER_HID_DETECTOR_IP ("Turtle Beach Vulcan II TKL",     DetectRoccatVulcanKeyboardControllers,      TURTLE_BEACH_VID, TURTLE_BEACH_VULCAN_II_TKL_PID,   1,          11);

/*-----------------------------------------------------------------*\
|  MICE                                                             |
\*-----------------------------------------------------------------*/
REGISTER_HID_DETECTOR_IPU("Roccat Burst Core",              DetectRoccatBurstCoreControllers,           ROCCAT_VID, ROCCAT_BURST_CORE_PID,         3, 0xFF01,  1 );
REGISTER_HID_DETECTOR_IPU("Roccat Burst Pro",               DetectRoccatBurstProControllers,            ROCCAT_VID, ROCCAT_BURST_PRO_PID,          3, 0xFF01,  1 );
REGISTER_HID_DETECTOR_IPU("Roccat Burst Pro Air",           DetectRoccatBurstProAirControllers,         ROCCAT_VID, ROCCAT_BURST_PRO_AIR_PID,      0, 0x01,    2 );

REGISTER_HID_DETECTOR_IPU("Roccat Kone Aimo",               DetectRoccatMouseControllers,               ROCCAT_VID, ROCCAT_KONE_AIMO_PID,          0, 0x0B,    0 );
REGISTER_HID_DETECTOR_IPU("Roccat Kone Aimo 16K",           DetectRoccatMouseControllers,               ROCCAT_VID, ROCCAT_KONE_AIMO_16K_PID,      0, 0x0B,    0 );

REGISTER_HID_DETECTOR_IPU("Roccat Kone Pro",                DetectRoccatKoneProControllers,             ROCCAT_VID, ROCCAT_KONE_PRO_PID,           3, 0xFF01,  1 );
REGISTER_HID_DETECTOR_IPU("Roccat Kone Pro Air",            DetectRoccatKoneProAirControllers,          ROCCAT_VID, ROCCAT_KONE_PRO_AIR_PID,       2, 0xFF00,  1 );
REGISTER_HID_DETECTOR_IPU("Roccat Kone Pro Air (Wired)",    DetectRoccatKoneProAirControllers,          ROCCAT_VID, ROCCAT_KONE_PRO_AIR_WIRED_PID, 1, 0xFF13,  1 );

REGISTER_HID_DETECTOR_IPU("Roccat Kone XP",                 DetectRoccatKoneXPControllers,              ROCCAT_VID, ROCCAT_KONE_XP_PID,            3, 0xFF01,  1 );

REGISTER_HID_DETECTOR_IPU("Roccat Kova",                    DetectRoccatKovaControllers,                ROCCAT_VID, ROCCAT_KOVA_PID,               0, 0x0B,    0 );

/*-----------------------------------------------------------------*\
| MOUSEMATS                                                         |
\*-----------------------------------------------------------------*/
REGISTER_HID_DETECTOR_IPU("Roccat Sense Aimo Mid",          DetectRoccatSenseAimoControllers,           ROCCAT_VID, ROCCAT_SENSE_AIMO_MID_PID,     0, 0xFF01,  1 );
REGISTER_HID_DETECTOR_IPU("Roccat Sense Aimo XXL",          DetectRoccatSenseAimoControllers,           ROCCAT_VID, ROCCAT_SENSE_AIMO_XXL_PID,     0, 0xFF01,  1 );

/*-----------------------------------------------------------------*\
| HEADSETS                                                          |
\*-----------------------------------------------------------------*/
REGISTER_HID_DETECTOR_IPU("Roccat Elo 7.1",                 DetectRoccatEloControllers,                 ROCCAT_VID, ROCCAT_ELO_PID,                3, 0x0C,    1 );
