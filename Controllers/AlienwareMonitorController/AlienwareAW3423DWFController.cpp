#include "AlienwareAW3423DWFController.h"
#include <cstring>
#include <chrono>
#include <iostream>
#include <ostream>
#include <thread>

using namespace std::chrono_literals;

const std::vector<std::vector<unsigned char>> AlienwareAW3423DWFController::OEM_KEYS = {
    {// Key 0
     0x18, 0x18, 0x49, 0x49, 0x1b, 0x1b, 0x6b, 0x26, 0x73, 0x00, 0x1b, 0x70, 0x35, 0x3d, 0x3d, 0xa1},
    {// Key 1
     0x8f, 0x8f, 0x64, 0xe9, 0x9c, 0x7c, 0x08, 0xd5, 0xaa, 0xd1, 0x43, 0x45, 0x79, 0x79, 0x79},
    {// Key 2
     0x41, 0x6b, 0x56, 0xcd, 0xc9, 0x83, 0x4c, 0x5a, 0x94, 0xdc, 0xaf, 0x01, 0xba, 0x80, 0x6d, 0x38, 0xdf, 0xc2, 0xeb},
    {// Key 3
     0x6f, 0x45, 0x23, 0xb8, 0xbc, 0xf6, 0x43, 0x8d, 0x6e, 0x9b, 0xe8, 0x46, 0x38, 0x58, 0x6a, 0x67, 0x4d},
    {// Key 4
     0x46, 0xc1, 0x47, 0xe8, 0x5d, 0xad, 0x3e, 0x2d, 0x72, 0x64, 0x3f, 0xe5, 0xb3, 0xdc, 0x21, 0x6c, 0xb9, 0xac, 0xed},
    {// Key 5
     0x74, 0x95, 0xe6, 0x20, 0xb0, 0x10, 0x7b, 0xd0, 0x4d, 0x19, 0x92, 0xa4, 0xf3, 0x8e, 0x1b},
    {// Key 6
     0xd0, 0x65, 0x8d, 0xad, 0x3c, 0xe8, 0x68, 0x6c, 0x38, 0xa6, 0xfb, 0xee, 0xcf, 0x2e, 0x50, 0x50, 0x25, 0x71},
    {// Key 7
     0xf5, 0x3f, 0xc1, 0x39, 0x44, 0x3a, 0x31, 0x79, 0x0d, 0xb1, 0x82, 0x76},
    {// Key 8
     0x95, 0xed, 0xcb, 0xb8, 0x9a, 0x5b, 0x27, 0x95, 0xfd, 0x02, 0x99, 0x62, 0x82, 0xa9, 0xbf}};

// Constructeur avec initialisation explicite
AlienwareAW3423DWFController::AlienwareAW3423DWFController(hid_device *dev_handle, const char *path) : dev(dev_handle), location(path)
{
    // Configuration explicite des endpoints
    hid_set_nonblocking(dev, 1);
}

void AlienwareAW3423DWFController::SendControlPacket(const unsigned char *data, size_t length)
{
    unsigned char buffer[256] = {0x00};
    buffer[0] = 0x00; // Report ID
    memcpy(buffer + 1, data, length);

    hid_write(dev, buffer, length + 1);
    std::this_thread::sleep_for(10ms);
}

std::vector<unsigned char> AlienwareAW3423DWFController::GetReportResponse()
{
    uint8_t buffer[193];

    memset(buffer, 0, 193);

    int send_res = hid_get_input_report(dev, buffer, 193);
    if (send_res < 0)
    {
        std::wcout << "Error sending feature report: " << hid_error(dev) << std::endl;
    }

    std::wcout << "Response bytes: ";
    for (int i = 1; i < 17; i++)
    {
        std::wcout << std::hex << (int)buffer[i] << " ";
    }
    std::wcout << std::endl;

    return std::vector<unsigned char>(buffer + 1, buffer + 18);
}

void AlienwareAW3423DWFController::PerformLogin()
{
    // Étape 1: Envoi SET_REPORT avec interface 0x20
    unsigned char init_packet[64] = {
        0x40, 0xE1, 0x01};
    SendControlPacket(init_packet, 4);

    // Étape 2: GET_REPORT sur interface 0x20
    auto response = GetReportResponse();

    // Étape 3: Génération clé avec index 7
    auto key = GenerateKey(response, 7);

    // Étape 4: Envoi login packet sur interface 0x20
    unsigned char login_packet[192] = {0x00};
    login_packet[0] = 0x40;
    login_packet[1] = 0xE1;
    login_packet[2] = 0x02;
    memcpy(login_packet + 64, key.data(), key.size());

    SendControlPacket(login_packet, 192);
}

void AlienwareAW3423DWFController::SendColor(unsigned char led_id, unsigned char r, unsigned char g, unsigned char b)
{
    unsigned char led_id_2 = (led_id == 0x01) ? 0xf6 : (led_id == 0x02) ? 0xf5 : (led_id == 0x08) ? 0xff : 0xfc;

    std::wcout << "Sending color to LED " << std::hex << (int)led_id << " with RGB values: " << (int)r << ", " << (int)g << ", " << (int)b << std::endl;

    PerformLogin();

    // Construction du paquet couleur pour interface 0x20
    unsigned char color_packet[192] = {0x00}; // Initialize all to 0x00

    // Set the initial values
    color_packet[0] = 0x40;
    color_packet[1] = 0xC6;
    color_packet[6] = 0x0A;
    color_packet[8] = 0x6E;
    color_packet[10] = 0x82;
    color_packet[64] = 0x51;
    color_packet[65] = 0x87;
    color_packet[66] = 0xD0;
    color_packet[67] = 0x04;

    // Set the color values
    color_packet[68] = led_id;
    color_packet[69] = r;
    color_packet[70] = g;
    color_packet[71] = b;
    color_packet[72] = 0x64;
    color_packet[73] = led_id_2;

    SendControlPacket(color_packet, 192);
}

std::vector<unsigned char> AlienwareAW3423DWFController::GenerateKey(
    const std::vector<unsigned char> &response, int key_index)
{
    std::vector<unsigned char> syn_key(8, 0);
    const auto &oem_key = OEM_KEYS[key_index];

    size_t sk_idx = 0, ok_idx = 0;
    while (ok_idx < oem_key.size() && sk_idx < 8)
    {
        unsigned char ok_sub_len = (oem_key[ok_idx] & 1) + ((oem_key[ok_idx] & 0x10) >> 4);

        for (unsigned int i = 0; i < ok_sub_len && sk_idx < 8; i++)
        {
            syn_key[sk_idx] = oem_key[ok_idx + 1] ^ oem_key[ok_idx];
            ok_idx++;
            sk_idx++;
        }
        ok_idx++;
    }

    // Process response
    std::vector<unsigned char> out_buffer;
    if ((response[15] | (response[0] << 8)) % 2 != 0)
    {
        out_buffer = std::vector<unsigned char>(response.begin(), response.begin() + 8);
        unsigned char idx = response[14] & 0x07;
        out_buffer[idx] ^= response[idx + 8];
    }
    else
    {
        out_buffer = std::vector<unsigned char>(response.begin() + 8, response.end());
        unsigned char idx = response[6] & 0x07;
        out_buffer[idx] ^= response[idx];
    }

    // XOR with syn_key
    for (size_t i = 0; i < 8; i++)
        syn_key[i] ^= out_buffer[i];

    return syn_key;
}

// Destructeur
AlienwareAW3423DWFController::~AlienwareAW3423DWFController()
{
    if (dev)
    {
        hid_close(dev);
        dev = nullptr;
    }
}

// GetLocation
std::string AlienwareAW3423DWFController::GetLocation()
{
    return "HID: " + location;
}

// GetSerialString
std::string AlienwareAW3423DWFController::GetSerialString()
{
    wchar_t serial[256];
    if (hid_get_serial_number_string(dev, serial, 256) >= 0)
    {
        std::wstring ws(serial);
        return std::string(ws.begin(), ws.end());
    }
    return "";
}
