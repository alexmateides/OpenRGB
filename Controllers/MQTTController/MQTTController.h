/*---------------------------------------------------------*\
| MQTTController.h                                          |
|                                                           |
|   Driver for MQTT protocol devices                        |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <thread>
#include <atomic>
#include <mutex>

#ifdef _WIN32
#include <winsock2.h>
#else
#include <sys/socket.h>
#endif

#define MQTT_DEFAULT_PORT       1883
#define MQTT_KEEPALIVE         60
#define MQTT_MAX_PACKET_SIZE   1024

enum mqtt_topic_type
{
    MQTT_TOPIC_HA_RGB = 0,      // Home Assistant: light/device_id/rgb/set
    MQTT_TOPIC_TASMOTA,         // Tasmota: cmnd/device_id/Color
    MQTT_TOPIC_ESPHOME,         // ESPHome: device_id/light/rgb_light/command
    MQTT_TOPIC_CUSTOM           // Custom topic format
};

struct MQTTDevice
{
    std::string         name;
    std::string         broker_host;
    uint16_t            broker_port;
    std::string         device_id;
    uint32_t            num_leds;
    mqtt_topic_type     topic_type;
    std::string         custom_topic;
    std::string         username;
    std::string         password;
};

class MQTTController
{
public:
    MQTTController(const std::vector<MQTTDevice>& devices);
    ~MQTTController();

    void                UpdateLEDs(const std::vector<uint32_t>& colors);
    
private:
    std::vector<MQTTDevice> devices;
#ifdef _WIN32
    SOCKET                  sockfd;
#else
    int                     sockfd;
#endif
    std::atomic<bool>       connected;
    uint16_t                packet_id;
    std::mutex              publish_mutex;
    
    bool                    InitializeSocket();
    void                    CloseSocket();
    bool                    ConnectToBroker(const MQTTDevice& device);
    bool                    PublishRGB(const MQTTDevice& device, uint8_t r, uint8_t g, uint8_t b);
    std::string             GetTopic(const MQTTDevice& device);
    std::string             FormatPayload(const MQTTDevice& device, uint8_t r, uint8_t g, uint8_t b);
    bool                    SendMQTTPacket(const uint8_t* data, size_t length);
    std::vector<uint8_t>    BuildConnectPacket(const MQTTDevice& device);
    std::vector<uint8_t>    BuildPublishPacket(const std::string& topic, const std::string& payload);
};
