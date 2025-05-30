/*---------------------------------------------------------*\
| RGBController_MQTT.cpp                                    |
|                                                           |
|   RGBController for MQTT devices                          |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "RGBController_MQTT.h"
#include "LogManager.h"

/**------------------------------------------------------------------*\
    @name MQTT Devices
    @category LEDStrip
    @type Network
    @save :x:
    @direct :white_check_mark:
    @effects :x:
    @detectors DetectMQTTControllers
    @comment
\*-------------------------------------------------------------------*/

RGBController_MQTT::RGBController_MQTT(std::vector<MQTTDevice> device_list)
{
    devices = device_list;
    name = "MQTT Device Group";
    type = DEVICE_TYPE_LEDSTRIP;
    description = "MQTT Protocol Device";
    location = "MQTT: ";

    if(devices.size() == 1)
        name = devices[0].name;
    else if(!devices[0].broker_host.empty())
        name += " (" + devices[0].broker_host + ")";

    if(!devices[0].broker_host.empty())
        location += devices[0].broker_host + ":" + std::to_string(devices[0].broker_port);

    mode Direct;
    Direct.name = "Direct";
    Direct.value = 0;
    Direct.flags = MODE_FLAG_HAS_PER_LED_COLOR | MODE_FLAG_HAS_BRIGHTNESS;
    Direct.color_mode = MODE_COLORS_PER_LED;
    Direct.brightness_min = 0;
    Direct.brightness_max = 100;
    Direct.brightness = 100;
    modes.push_back(Direct);

    controller = new MQTTController(devices);
    SetupZones();
}

RGBController_MQTT::~RGBController_MQTT()
{
    delete controller;
}

void RGBController_MQTT::SetupZones()
{
    for(std::size_t zone_idx = 0; zone_idx < devices.size(); zone_idx++)
    {
        zone led_zone;
        led_zone.name = devices[zone_idx].name;
        led_zone.type = ZONE_TYPE_LINEAR;
        led_zone.leds_min = devices[zone_idx].num_leds;
        led_zone.leds_max = devices[zone_idx].num_leds;
        led_zone.leds_count = devices[zone_idx].num_leds;
        led_zone.matrix_map = nullptr;
        zones.push_back(led_zone);
    }

    for(std::size_t zone_idx = 0; zone_idx < zones.size(); zone_idx++)
    {
        for(std::size_t led_idx = 0; led_idx < zones[zone_idx].leds_count; led_idx++)
        {
            led new_led;
            new_led.name = zones[zone_idx].name + " LED " + std::to_string(led_idx + 1);
            new_led.value = 0;
            leds.push_back(new_led);
        }
    }
    SetupColors();
}

void RGBController_MQTT::ResizeZone(int /*zone*/, int /*new_size*/)
{
}

void RGBController_MQTT::DeviceUpdateLEDs()
{
    if(controller == nullptr)
    {
        LOG_ERROR("[RGBController_MQTT] Controller not initialized");
        return;
    }

    std::vector<uint32_t> brightness_adjusted_colors;
    brightness_adjusted_colors.reserve(colors.size());
    float brightness_scale = (float)modes[active_mode].brightness / 100.0f;
    
    for(const auto& color : colors)
    {
        uint8_t r = color & 0xFF;
        uint8_t g = (color >> 8) & 0xFF;
        uint8_t b = (color >> 16) & 0xFF;
        r = (uint8_t)(r * brightness_scale);
        g = (uint8_t)(g * brightness_scale);
        b = (uint8_t)(b * brightness_scale);
        uint32_t adjusted_color = r | (g << 8) | (b << 16);
        brightness_adjusted_colors.push_back(adjusted_color);
    }

    controller->UpdateLEDs(brightness_adjusted_colors);
}

void RGBController_MQTT::UpdateZoneLEDs(int /*zone*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MQTT::UpdateSingleLED(int /*led*/)
{
    DeviceUpdateLEDs();
}

void RGBController_MQTT::DeviceUpdateMode()
{
}

void RGBController_MQTT::SetCustomMode()
{
    active_mode = 0;
}
