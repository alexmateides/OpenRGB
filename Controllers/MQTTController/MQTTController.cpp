/*---------------------------------------------------------*\
| MQTTController.cpp                                        |
|                                                           |
|   Driver for MQTT protocol devices                        |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "MQTTController.h"
#include "LogManager.h"
#include <cstring>
#include <sstream>
#include <iomanip>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif

MQTTController::MQTTController(const std::vector<MQTTDevice>& device_list)
{
    devices = device_list;
#ifdef _WIN32
    sockfd = INVALID_SOCKET;
#else
    sockfd = -1;
#endif
    connected = false;
    packet_id = 1;
    
    InitializeSocket();
}

MQTTController::~MQTTController()
{
    CloseSocket();
}

bool MQTTController::InitializeSocket()
{
#ifdef _WIN32
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
    {
        LOG_ERROR("[MQTTController] WSAStartup failed");
        return false;
    }
#endif

    sockfd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
#ifdef _WIN32
    if (sockfd == INVALID_SOCKET)
#else
    if (sockfd < 0)
#endif
    {
        LOG_ERROR("[MQTTController] Failed to create socket");
#ifdef _WIN32
        WSACleanup();
#endif
        return false;
    }
    return true;
}

void MQTTController::CloseSocket()
{
#ifdef _WIN32
    if (sockfd != INVALID_SOCKET)
    {
        closesocket(sockfd);
        WSACleanup();
        sockfd = INVALID_SOCKET;
    }
#else
    if (sockfd >= 0)
    {
        close(sockfd);
        sockfd = -1;
    }
#endif
    connected = false;
}

void MQTTController::UpdateLEDs(const std::vector<uint32_t>& colors)
{
    std::lock_guard<std::mutex> lock(publish_mutex);
    
    uint32_t color_index = 0;
    
    for (const auto& device : devices)
    {
        if (color_index >= colors.size()) break;
        
        if (!connected.load())
        {
            if (!ConnectToBroker(device))
                continue;
        }
        
        // For single LED devices or taking average color
        uint32_t avg_color = colors[color_index];
        if (device.num_leds > 1 && (color_index + device.num_leds) <= colors.size())
        {
            uint32_t total_r = 0, total_g = 0, total_b = 0;
            for (uint32_t i = 0; i < device.num_leds; i++)
            {
                uint32_t color = colors[color_index + i];
                total_r += color & 0xFF;
                total_g += (color >> 8) & 0xFF;
                total_b += (color >> 16) & 0xFF;
            }
            uint8_t avg_r = total_r / device.num_leds;
            uint8_t avg_g = total_g / device.num_leds;
            uint8_t avg_b = total_b / device.num_leds;
            avg_color = avg_r | (avg_g << 8) | (avg_b << 16);
        }
        
        uint8_t r = avg_color & 0xFF;
        uint8_t g = (avg_color >> 8) & 0xFF;
        uint8_t b = (avg_color >> 16) & 0xFF;
        
        PublishRGB(device, r, g, b);
        color_index += device.num_leds;
    }
}

bool MQTTController::ConnectToBroker(const MQTTDevice& device)
{
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(device.broker_port);
    
    if (inet_pton(AF_INET, device.broker_host.c_str(), &server_addr.sin_addr) <= 0)
    {
        LOG_ERROR("[MQTTController] Invalid broker address: %s", device.broker_host.c_str());
        return false;
    }
    
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        return false;
    }
    
    std::vector<uint8_t> connect_packet = BuildConnectPacket(device);
    if (!SendMQTTPacket(connect_packet.data(), connect_packet.size()))
    {
        return false;
    }
    
    connected = true;
    LOG_INFO("[MQTTController] Connected to broker %s:%d", device.broker_host.c_str(), device.broker_port);
    return true;
}

bool MQTTController::PublishRGB(const MQTTDevice& device, uint8_t r, uint8_t g, uint8_t b)
{
    if (!connected.load()) return false;
    
    std::string topic = GetTopic(device);
    std::string payload = FormatPayload(device, r, g, b);
    
    std::vector<uint8_t> publish_packet = BuildPublishPacket(topic, payload);
    return SendMQTTPacket(publish_packet.data(), publish_packet.size());
}

std::string MQTTController::GetTopic(const MQTTDevice& device)
{
    switch (device.topic_type)
    {
        case MQTT_TOPIC_HA_RGB:
            return "light/" + device.device_id + "/rgb/set";
        case MQTT_TOPIC_TASMOTA:
            return "cmnd/" + device.device_id + "/Color";
        case MQTT_TOPIC_ESPHOME:
            return device.device_id + "/light/rgb_light/command";
        case MQTT_TOPIC_CUSTOM:
            return device.custom_topic;
        default:
            return "openrgb/" + device.device_id + "/rgb";
    }
}

std::string MQTTController::FormatPayload(const MQTTDevice& device, uint8_t r, uint8_t g, uint8_t b)
{
    std::stringstream ss;
    
    switch (device.topic_type)
    {
        case MQTT_TOPIC_HA_RGB:
            ss << (int)r << "," << (int)g << "," << (int)b;
            break;
        case MQTT_TOPIC_TASMOTA:
            ss << std::hex << std::setfill('0') 
               << std::setw(2) << (int)r 
               << std::setw(2) << (int)g 
               << std::setw(2) << (int)b;
            break;
        case MQTT_TOPIC_ESPHOME:
            ss << "{\"state\":\"ON\",\"color\":{\"r\":" << (int)r 
               << ",\"g\":" << (int)g << ",\"b\":" << (int)b << "}}";
            break;
        case MQTT_TOPIC_CUSTOM:
        default:
            ss << "{\"r\":" << (int)r << ",\"g\":" << (int)g << ",\"b\":" << (int)b << "}";
            break;
    }
    
    return ss.str();
}

bool MQTTController::SendMQTTPacket(const uint8_t* data, size_t length)
{
#ifdef _WIN32
    if (sockfd == INVALID_SOCKET) return false;
#else
    if (sockfd < 0) return false;
#endif
    
    int bytes_sent = send(sockfd, reinterpret_cast<const char*>(data), static_cast<int>(length), 0);
    return bytes_sent == static_cast<int>(length);
}

std::vector<uint8_t> MQTTController::BuildConnectPacket(const MQTTDevice& device)
{
    std::vector<uint8_t> packet;
    
    // Fixed header: CONNECT packet
    packet.push_back(0x10);  // Message type: CONNECT
    
    // Variable header
    std::string protocol_name = "MQTT";
    std::string client_id = "OpenRGB_" + device.device_id;
    
    // Calculate remaining length
    size_t remaining_length = 2 + protocol_name.length() + 1 + 1 + 2 + 2 + client_id.length();
    
    if (!device.username.empty())
    {
        remaining_length += 2 + device.username.length();
        if (!device.password.empty())
            remaining_length += 2 + device.password.length();
    }
    
    packet.push_back(static_cast<uint8_t>(remaining_length));
    
    // Protocol name length + name
    packet.push_back(0x00);
    packet.push_back(static_cast<uint8_t>(protocol_name.length()));
    for (char c : protocol_name)
        packet.push_back(c);
    
    // Protocol level
    packet.push_back(0x04);  // MQTT 3.1.1
    
    // Connect flags
    uint8_t connect_flags = 0x02;  // Clean session
    if (!device.username.empty())
    {
        connect_flags |= 0x80;  // Username flag
        if (!device.password.empty())
            connect_flags |= 0x40;  // Password flag
    }
    packet.push_back(connect_flags);
    
    // Keep alive
    packet.push_back(0x00);
    packet.push_back(MQTT_KEEPALIVE);
    
    // Client ID length + ID
    packet.push_back(0x00);
    packet.push_back(static_cast<uint8_t>(client_id.length()));
    for (char c : client_id)
        packet.push_back(c);
    
    // Username and password if provided
    if (!device.username.empty())
    {
        packet.push_back(0x00);
        packet.push_back(static_cast<uint8_t>(device.username.length()));
        for (char c : device.username)
            packet.push_back(c);
        
        if (!device.password.empty())
        {
            packet.push_back(0x00);
            packet.push_back(static_cast<uint8_t>(device.password.length()));
            for (char c : device.password)
                packet.push_back(c);
        }
    }
    
    return packet;
}

std::vector<uint8_t> MQTTController::BuildPublishPacket(const std::string& topic, const std::string& payload)
{
    std::vector<uint8_t> packet;
    
    // Fixed header: PUBLISH packet
    packet.push_back(0x30);  // Message type: PUBLISH, QoS 0
    
    // Calculate remaining length
    size_t remaining_length = 2 + topic.length() + payload.length();
    packet.push_back(static_cast<uint8_t>(remaining_length));
    
    // Topic length + topic
    packet.push_back(static_cast<uint8_t>(topic.length() >> 8));
    packet.push_back(static_cast<uint8_t>(topic.length() & 0xFF));
    for (char c : topic)
        packet.push_back(c);
    
    // Payload
    for (char c : payload)
        packet.push_back(c);
    
    return packet;
}
