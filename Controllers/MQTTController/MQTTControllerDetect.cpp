/*---------------------------------------------------------*\
| MQTTControllerDetect.cpp                                  |
|                                                           |
|   Detector for MQTT devices                               |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <string>
#include <vector>
#include "Detector.h"
#include "RGBController.h"
#include "RGBController_MQTT.h"
#include "SettingsManager.h"
#include "LogManager.h"
#include "nlohmann/json.hpp"

using json = nlohmann::json;

void DetectMQTTControllers()
{
    json mqtt_settings;
    std::vector<std::vector<MQTTDevice>> device_lists;
    MQTTDevice dev;

    mqtt_settings = ResourceManager::get()->GetSettingsManager()->GetSettings("MQTTDevices");

    if(mqtt_settings.contains("devices"))
    {
        for(unsigned int device_idx = 0; device_idx < mqtt_settings["devices"].size(); device_idx++)
        {
            dev.name = "";
            dev.broker_host = "";
            dev.broker_port = MQTT_DEFAULT_PORT;
            dev.device_id = "";
            dev.num_leds = 1;
            dev.topic_type = MQTT_TOPIC_HA_RGB;
            dev.custom_topic = "";
            dev.username = "";
            dev.password = "";

            if(mqtt_settings["devices"][device_idx].contains("name"))
                dev.name = mqtt_settings["devices"][device_idx]["name"];
            if(mqtt_settings["devices"][device_idx].contains("broker_host"))
                dev.broker_host = mqtt_settings["devices"][device_idx]["broker_host"];
            if(mqtt_settings["devices"][device_idx].contains("broker_port"))
                dev.broker_port = mqtt_settings["devices"][device_idx]["broker_port"];
            if(mqtt_settings["devices"][device_idx].contains("device_id"))
                dev.device_id = mqtt_settings["devices"][device_idx]["device_id"];
            if(mqtt_settings["devices"][device_idx].contains("num_leds"))
                dev.num_leds = mqtt_settings["devices"][device_idx]["num_leds"];
            if(mqtt_settings["devices"][device_idx].contains("custom_topic"))
                dev.custom_topic = mqtt_settings["devices"][device_idx]["custom_topic"];
            if(mqtt_settings["devices"][device_idx].contains("username"))
                dev.username = mqtt_settings["devices"][device_idx]["username"];
            if(mqtt_settings["devices"][device_idx].contains("password"))
                dev.password = mqtt_settings["devices"][device_idx]["password"];

            if(mqtt_settings["devices"][device_idx].contains("data_format"))
            {
                if(mqtt_settings["devices"][device_idx]["data_format"].is_string())
                {
                    std::string format_val = mqtt_settings["devices"][device_idx]["data_format"];
                    if(format_val == "HA_RGB") dev.topic_type = MQTT_TOPIC_HA_RGB;
                    else if(format_val == "TASMOTA") dev.topic_type = MQTT_TOPIC_TASMOTA;
                    else if(format_val == "ESPHOME") dev.topic_type = MQTT_TOPIC_ESPHOME;
                    else if(format_val == "CUSTOM") dev.topic_type = MQTT_TOPIC_CUSTOM;
                }
                else
                {
                    dev.topic_type = static_cast<mqtt_topic_type>(mqtt_settings["devices"][device_idx]["data_format"]);
                }
            }

            if(dev.name.empty())
                dev.name = "MQTT Device " + std::to_string(device_idx + 1);
            if(dev.broker_host.empty())
            {
                LOG_ERROR("[MQTTController] Broker host required");
                continue;
            }
            if(dev.device_id.empty())
            {
                LOG_ERROR("[MQTTController] Device ID required");
                continue;
            }
            if(dev.num_leds == 0)
            {
                LOG_ERROR("[MQTTController] LED count required");
                continue;
            }

            bool device_added_to_existing_list = false;

            for(unsigned int list_idx = 0; list_idx < device_lists.size(); list_idx++)
            {
                for(unsigned int existing_device_idx = 0; existing_device_idx < device_lists[list_idx].size(); existing_device_idx++)
                {
                    if(dev.broker_host == device_lists[list_idx][existing_device_idx].broker_host && 
                       dev.broker_port == device_lists[list_idx][existing_device_idx].broker_port)
                    {
                        device_lists[list_idx].push_back(dev);
                        device_added_to_existing_list = true;
                        break;
                    }
                }
                if(device_added_to_existing_list) break;
            }

            if(!device_added_to_existing_list)
            {
                std::vector<MQTTDevice> new_list;
                new_list.push_back(dev);
                device_lists.push_back(new_list);
            }
        }

        for(unsigned int list_idx = 0; list_idx < device_lists.size(); list_idx++)
        {
            RGBController_MQTT* rgb_controller = new RGBController_MQTT(device_lists[list_idx]);
            ResourceManager::get()->RegisterRGBController(rgb_controller);
            LOG_INFO("[MQTTController] Created controller for %s:%d", 
                     device_lists[list_idx][0].broker_host.c_str(),
                     device_lists[list_idx][0].broker_port);
        }
    }
}

REGISTER_DETECTOR("MQTT", DetectMQTTControllers);
