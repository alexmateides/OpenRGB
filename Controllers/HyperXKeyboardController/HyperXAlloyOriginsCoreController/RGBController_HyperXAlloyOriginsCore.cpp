/*---------------------------------------------------------*\
| RGBController_HyperXAlloyOriginsCore.cpp                  |
|                                                           |
|   RGBController for HyperX Alloy Origins Core keyboard    |
|                                                           |
|   Volodymyr Nazarchuk (Vavooon)               28 Apr 2021 |
|   carlos jordao                               15 Mar 2025 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <bits/stdc++.h>
#include <QApplication>
#include <QInputMethod>
#include <QLocale>
#include "LogManager.h"
#include "RGBControllerKeyNames.h"
#include "RGBController_HyperXAlloyOriginsCore.h"

using namespace std::chrono_literals;

#define HYPERX_MIN_BRIGHTNESS   0
#define HYPERX_MAX_BRIGHTNESS 255


/*--------------------------------------------------------------------------------*\
| This keyboard (TKL) always receives 95 leds colors.                              |
| * Some indexes are just blank (unused).                                          |
| * Regional layouts have a few different enabled or disabled led indexes.         |
| * All indexes need to be sent anyway. Declaring all of them makes it easier to   |
|   add new layouts without creating a new matrix map.                             |
\*--------------------------------------------------------------------------------*/
struct led_index {
   const char *name;
   unsigned int index;
};

static led_index led_names[] =
{
    {KEY_EN_ESCAPE,           0},
    {KEY_EN_F1,               1},
    {KEY_EN_F2,               2},
    {KEY_EN_F3,               3},
    {KEY_EN_F4,               4},
    {KEY_EN_F5,               5},
    {KEY_EN_F6,               6},
    {KEY_EN_F7,               7},

    {KEY_EN_BACK_TICK,        8}, 
    {KEY_EN_1,                9},
    {KEY_EN_2,               10},
    {KEY_EN_3,               11},
    {KEY_EN_4,               12},
    {KEY_EN_5,               13},
    {KEY_EN_6,               14},
    {KEY_EN_7,               15},
    {KEY_EN_8,               16},

    {KEY_EN_TAB,             17},
    {KEY_EN_Q,               18},
    {KEY_EN_W,               19},
    {KEY_EN_E,               20},
    {KEY_EN_R,               21},
    {KEY_EN_T,               22},
    {KEY_EN_Y,               23},
    {KEY_EN_U,               24},

    {KEY_EN_CAPS_LOCK,       25},
    {KEY_EN_A,               26},
    {KEY_EN_S,               27},
    {KEY_EN_D,               28},
    {KEY_EN_F,               29},
    {KEY_EN_G,               30},
    {KEY_EN_H,               31},
    {KEY_EN_J,               32},

    {KEY_EN_LEFT_SHIFT,      33},
    {KEY_EN_UNUSED,          34}, // * not in the ANSI

    {KEY_EN_Z,               35},
    {KEY_EN_X,               36},
    {KEY_EN_C,               37},
    {KEY_EN_V,               38},
    {KEY_EN_B,               39},
    {KEY_EN_N,               40},

    {KEY_EN_LEFT_CONTROL,    41},
    {KEY_EN_LEFT_WINDOWS,    42},
    {KEY_EN_LEFT_ALT,        43},

    {KEY_EN_UNUSED,          44},
    {KEY_EN_SPACE,           45},
    {KEY_EN_UNUSED,          46},
    {KEY_EN_UNUSED,          47},

    // End of first section

    {KEY_EN_F8,              48},
    {KEY_EN_F9,              49},
    {KEY_EN_F10,             50},
    {KEY_EN_F11,             51},
    {KEY_EN_F12,             52},
    {KEY_EN_PRINT_SCREEN,    53},
    {KEY_EN_SCROLL_LOCK,     54},
    {KEY_EN_PAUSE_BREAK,     55},

    {KEY_EN_9,               56},
    {KEY_EN_0,               57},
    {KEY_EN_MINUS,           58},
    {KEY_EN_EQUALS,          59},
    {KEY_EN_BACKSPACE,       60},
    {KEY_EN_INSERT,          61},
    {KEY_EN_HOME,            62},
    {KEY_EN_PAGE_UP,         63},

    {KEY_EN_I,               64},
    {KEY_EN_O,               65},
    {KEY_EN_P,               66},
    {KEY_EN_LEFT_BRACKET,    67},
    {KEY_EN_RIGHT_BRACKET,   68},

    {KEY_EN_ANSI_BACK_SLASH, 69}, // * ansi layout

    {KEY_EN_DELETE,          70},
    {KEY_EN_END,             71},
    {KEY_EN_PAGE_DOWN,       72},

    {KEY_EN_K,               73},
    {KEY_EN_L,               74},
    {KEY_EN_SEMICOLON,       75},
    {KEY_EN_QUOTE,           76},

    {KEY_EN_POUND,           77}, // not in the ANSI layout
    {KEY_EN_ANSI_ENTER,      78},

    {KEY_EN_M,               79},
    {KEY_EN_COMMA,           80},
    {KEY_EN_PERIOD,          81},
    {KEY_EN_UNUSED,          82}, // not in the ANSI layout
    {KEY_EN_FORWARD_SLASH,   83},

    {KEY_EN_RIGHT_SHIFT,     84},
    {KEY_EN_UP_ARROW,        85},
    {KEY_EN_RIGHT_ALT,       86},
    {KEY_EN_RIGHT_FUNCTION,  87},
    {KEY_EN_MENU,            88},

    {KEY_EN_RIGHT_CONTROL,   89},

    {KEY_EN_LEFT_ARROW,      90},
    {KEY_EN_DOWN_ARROW,      91},
    {KEY_EN_RIGHT_ARROW,     92},

    {KEY_EN_UNUSED,          93},
    {KEY_EN_UNUSED,          94},
    {KEY_EN_UNUSED,          95}
};


/**------------------------------------------------------------------*\
    @name HyperX Alloy Origins Core
    @category Keyboard
    @type USB
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectHyperXAlloyOriginsCore
    @comment
\*-------------------------------------------------------------------*/

RGBController_HyperXAlloyOriginsCore::RGBController_HyperXAlloyOriginsCore(HyperXAlloyOriginsCoreController* controller_ptr)
{
    controller  = controller_ptr;

    name        = "HyperX Alloy Origins Core Keyboard Device";
    vendor      = "HyperX";
    type        = DEVICE_TYPE_KEYBOARD;
    description = "HyperX Alloy Origins Core Keyboard Device";
    location    = controller->GetDeviceLocation();
    serial      = controller->GetSerialString();
    version     = controller->GetFirmwareVersion();

    mode Direct;
    Direct.name             = "Direct";
    Direct.value            = 0xFFFF;
    Direct.flags            = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS;
    Direct.brightness_min   = HYPERX_MIN_BRIGHTNESS;
    Direct.brightness_max   = HYPERX_MAX_BRIGHTNESS;
    Direct.brightness       = HYPERX_MAX_BRIGHTNESS;
    Direct.color_mode       = MODE_COLORS_PER_LED;
    modes.push_back(Direct);

    SetupZones();

    /*-----------------------------------------------------*\
    | The HyperX Origins Core requires a packet within few  |
    | seconds of sending the lighting change in order to    |
    | not revert back into current profile.  Start a thread |
    | to continuously send color values each 10ms           |
    \*-----------------------------------------------------*/
    keepalive_thread_run = 1;
    keepalive_thread = new std::thread(&RGBController_HyperXAlloyOriginsCore::KeepaliveThread, this);
}

RGBController_HyperXAlloyOriginsCore::~RGBController_HyperXAlloyOriginsCore()
{
    keepalive_thread_run = 0;
    keepalive_thread->join();
    delete keepalive_thread;

    /*---------------------------------------------------------*\
    | Delete the matrix map                                     |
    \*---------------------------------------------------------*/
    for(unsigned int zone_index = 0; zone_index < zones.size(); zone_index++)
    {
        if(zones[zone_index].matrix_map != NULL)
        {
            delete zones[zone_index].matrix_map;
        }
    }

    delete controller;
}

void RGBController_HyperXAlloyOriginsCore::SetupZones()
{
    /*--------------------------------------------------*\
    | Only one zone. Removing the for loop statement.    |
    \*--------------------------------------------------*/
    KEYBOARD_LAYOUT keyboard_layout = KEYBOARD_LAYOUT::KEYBOARD_LAYOUT_DEFAULT;
    const unsigned int total_leds = sizeof(led_names) / sizeof(led_names[0]);
    std::unordered_map<std::string, unsigned int> um;
    zone new_zone;

    /*-------------------------------------------------------------*\
    | Hoping for a better way to find out keyboard variants         |
    \*-------------------------------------------------------------*/
    QInputMethod *input_method = QGuiApplication::inputMethod();
    QLocale input_layout = input_method->locale();
    std::string name_layout = input_layout.name().toStdString();
    
    new_zone.name  = ZONE_EN_KEYBOARD;
    new_zone.type  = ZONE_TYPE_MATRIX;

    /*-----------------------------------------------------*\
    |   Regional configuration can be done by setting       |
    |   the relevant keys based on the led map.             |
    \*-----------------------------------------------------*/
    if(name_layout == "pt_BR") 
    {
        keyboard_layout =  KEYBOARD_LAYOUT::KEYBOARD_LAYOUT_ABNT2;
        led_names[ 8].name = KEY_EN_QUOTE;
        led_names[34].name = KEY_EN_ISO_BACK_SLASH;
        led_names[67].name = KEY_NORD_ACUTE_GRAVE;
        led_names[68].name = KEY_EN_LEFT_BRACKET;
        led_names[69].name = KEY_EN_UNUSED;     // key not present on the ABNT2 layout
        led_names[75].name = KEY_FR_CEDILLA_C;
        led_names[76].name = KEY_BR_TILDE;
        led_names[77].name = KEY_EN_RIGHT_BRACKET;
        led_names[78].name = KEY_EN_ISO_ENTER;
        led_names[82].name = KEY_EN_SEMICOLON;
    }
    else 
    {
        keyboard_layout = KEYBOARD_LAYOUT::KEYBOARD_LAYOUT_ANSI_QWERTY;
    }
    /*-------------------------------------------------------------------*\
    | Create hashmap of all used keys to connect to the Keyboard layout   | 
    | and already push the leds.                                          |
    \*-------------------------------------------------------------------*/
    for(unsigned int led_idx = 0; led_idx < total_leds; led_idx++)
    {
        led new_led;
        new_led.name  = led_names[led_idx].name;
        new_led.value = led_names[led_idx].index;
        leds.push_back(new_led);

        if(strcmp(led_names[led_idx].name, KEY_EN_UNUSED)) 
            um.insert({led_names[led_idx].name, led_names[led_idx].index});
    }
    /*-------------------------------------------------------------------------------*\
    | Even if using a already existing layout, the leds still need to be mapped.      |
    | Extract the led index from the led structure to avoid rebuilding the            |
    | matrix map and set it in the KeyboardLayoutManager object.                      |
    \*-------------------------------------------------------------------------------*/
    KeyboardLayoutManager new_kb(keyboard_layout, KEYBOARD_SIZE::KEYBOARD_SIZE_TKL);
    matrix_map_type * keyboard_map  = new matrix_map_type;
    new_zone.matrix_map             = keyboard_map;
    new_zone.matrix_map->height     = new_kb.GetRowCount();
    new_zone.matrix_map->width      = new_kb.GetColumnCount();
    new_zone.matrix_map->map        = new unsigned int[keyboard_map->height * keyboard_map->width];
    new_zone.leds_count             = total_leds;
    new_zone.leds_min               = new_zone.leds_count;
    new_zone.leds_max               = new_zone.leds_count;

    for(unsigned int i=0; i < new_kb.GetKeyCount(); i++) 
    {
        std::string name = new_kb.GetKeyNameAt(i);
        if(name == KEY_EN_UNUSED)
            continue;
        unsigned int value = 0;
        auto it = um.find(name);
        if(it != um.end()) 
            value = it->second;
        else
            LOG_DEBUG("HyperXAlloyOriginsCoreController: not found key '%s' from keyboard in hashmap of led names. Default to zero", name.c_str());
        new_kb.SetKeyValueAt(i, value);
    }
    new_kb.GetKeyMap(keyboard_map->map, KEYBOARD_MAP_FILL_TYPE_VALUE, keyboard_map->height, keyboard_map->width);
    zones.push_back(new_zone);

    SetupColors();
}

void RGBController_HyperXAlloyOriginsCore::ResizeZone(int /*zone*/, int /*new_size*/)
{
    /*---------------------------------------------------------*\
    | This device does not support resizing zones               |
    \*---------------------------------------------------------*/
}

void RGBController_HyperXAlloyOriginsCore::DeviceUpdateLEDs()
{
    controller->SetLEDsDirect(colors);
}

void RGBController_HyperXAlloyOriginsCore::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_HyperXAlloyOriginsCore::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_HyperXAlloyOriginsCore::DeviceUpdateMode()
{
    controller->SetBrightness(modes[active_mode].brightness);
}

void RGBController_HyperXAlloyOriginsCore::KeepaliveThread()
{
    while(keepalive_thread_run.load())
    {
        if(active_mode == 0)
        {
            if((std::chrono::steady_clock::now() - last_update_time) > std::chrono::milliseconds(50))
            {
                UpdateLEDs();
            }
        }
        std::this_thread::sleep_for(10ms);
    }
}
