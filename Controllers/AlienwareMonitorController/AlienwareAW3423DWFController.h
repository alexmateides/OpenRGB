#pragma once

#include <hidapi.h>
#include <vector>
#include <string>
#include <thread>

class AlienwareAW3423DWFController
{
public:
    AlienwareAW3423DWFController(hid_device* dev_handle, const char* path);
    ~AlienwareAW3423DWFController();

    std::string GetLocation();
    std::string GetSerialString();
    void SendColor(unsigned char led_id, unsigned char r, unsigned char g, unsigned char b);

private:
    hid_device* dev;
    std::string location;
    unsigned char endpoint_out = 0x02; // Endpoint correct pour l'écriture
    unsigned char endpoint_in = 0x81;  // Endpoint correct pour la lecture

    static const std::vector<std::vector<unsigned char>> OEM_KEYS;

    void PerformLogin();
    std::vector<unsigned char> GenerateKey(const std::vector<unsigned char>& response, int key_index);
    void SendControlPacket(const unsigned char* data, size_t length);
    std::vector<unsigned char> GetReportResponse();
};
