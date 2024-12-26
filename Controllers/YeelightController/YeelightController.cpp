/*---------------------------------------------------------*\
| YeelightController.cpp                                    |
|                                                           |
|   Driver for Yeelight                                     |
|                                                           |
|   Adam Honse (CalcProgrammer1)                18 Jan 2021 |
|                                                           |
|   This file is part of the OpenRGB project       _ws.col.info == "49991 → 55444 Len=118"         |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include "YeelightController.h"
#include <nlohmann/json.hpp>
#include "LogManager.h"

using json = nlohmann::json;

YeelightController::YeelightController(std::string ip)
{
    /*-----------------------------------------------------------------*\
    | Fill in location string with device's IP address                  |
    \*-----------------------------------------------------------------*/
    location    = "IP: " + ip;

    last_command_time = std::chrono::steady_clock::now();
    session_active = false;

    /*-----------------------------------------------------------------*\
    | Open a TCP client sending to the device's IP, port 38899          |
    \*-----------------------------------------------------------------*/
    //port.tcp_client(ip.c_str(), "55443");

    // Use UDP instead of TCP for commands
    port.udp_client(ip.c_str(), "55444");

    StartUDPSession();
    SetPower();
}

void YeelightController::StartUDPSession()
{
    json command;

    // Prevent reinitialization if already active
    if (session_active)
    {
        LOG_DEBUG("[YeelightController] Session already active. Skipping reinitialization.");
        return;
    }

    session_active = false; // Mark session as inactive during reinitialization

    for (int attempt = 0; attempt < 5; ++attempt)
    {
        // Start UDP session
        command["id"] = 0;
        command["method"] = "udp_sess_new";
        command["params"] = json::array();

        std::string command_str = command.dump().append("\r\n");
        port.udp_write((char*)command_str.c_str(), (int)command_str.length());

        // Receive token response
        char buffer[256];
        int len = port.udp_listen_timeout(buffer, sizeof(buffer), 0, 1000000); // 1-second timeout
        if (len > 0)
        {
            std::string response(buffer, len);
            try
            {
                json token_response = json::parse(response);
                if (token_response.contains("params") && token_response["params"].contains("token"))
                {
                    token = token_response["params"]["token"].get<std::string>();

                    // Start a new keep-alive thread
                    session_active = true;
                    std::thread(&YeelightController::KeepAlive, this).detach();
                    LOG_DEBUG("[YeelightController] Session successfully initialized.");
                    return; // Success
                }
            }
            catch (const std::exception& e)
            {
                LOG_ERROR("[YeelightController] An error occurred during session initialization: %s", e.what());
            }
        }

        LOG_ERROR("[YeelightController] Failed to initialize session on attempt %d. Retrying...", attempt + 1);
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    session_active = false; // Mark session as inactive
    LOG_ERROR("[YeelightController] Failed to initialize session after 5 attempts.");
}


void YeelightController::KeepAlive()
{
    const int keep_alive_interval = 10; // seconds
    auto last_keep_alive_time = std::chrono::steady_clock::now();

    LOG_DEBUG("[YeelightController] KeepAlive thread started.");

    while (session_active)
    {
        // Listen for incoming responses
        char buffer[256];
        int len = port.udp_listen_timeout(buffer, sizeof(buffer), 0, 200000); // 200ms timeout

        if (len > 0)
        {
            std::string response(buffer, len);
            try
            {
                json parsed_response = json::parse(response);

                if (parsed_response.contains("error"))
                {
                    LOG_ERROR("[YeelightController] Error response received: %s", response.c_str());
                    if (parsed_response["error"]["code"] == -1)
                    {
                        LOG_ERROR("[YeelightController] Invalid session detected. Restarting...");
                        session_active = false;
                        StartUDPSession();
                        return;
                    }
                }
                else
                {
                    LOG_DEBUG("[YeelightController] Non-error response: %s", response.c_str());
                }
            }
            catch (const std::exception& e)
            {
                LOG_ERROR("[YeelightController] Failed to parse response: %s", e.what());
            }
        }

        // Send keep-alive if necessary
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - last_keep_alive_time).count();

        if (elapsed >= keep_alive_interval)
        {
            json command;
            command["id"] = 1;
            command["method"] = "udp_sess_keep_alive";
            command["params"] = { "keeplive_interval", keep_alive_interval };
            command["token"] = token;

            std::string command_str = command.dump().append("\r\n");
            port.udp_write((char*)command_str.c_str(), (int)command_str.length());

            last_keep_alive_time = now;
            LOG_DEBUG("[YeelightController] KeepAlive packet sent.");
        }

        // Slight delay to reduce CPU load
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    LOG_DEBUG("[YeelightController] KeepAlive thread exiting.");
}

YeelightController::~YeelightController()
{
}

std::string YeelightController::GetLocation()
{
    return(location);
}

std::string YeelightController::GetName()
{
    return("Yeelight");
}

std::string YeelightController::GetVersion()
{
    return("");
}

std::string YeelightController::GetManufacturer()
{
    return("Yeelight");
}

std::string YeelightController::GetUniqueID()
{
    return("");
}

void YeelightController::SetPower(bool power, int transition_time)
{
    if (current_power_state == power) {
        LOG_DEBUG("[YeelightController] Skipping SetPower: already in the desired state.");
        return;
    }

    json command;

    /*-----------------------------------------------------------------*\
    | Fill in the set_rgb command with RGB information.                 |
    | The bulb will not respond to 0, 0, 0, so if all channels are zero,|
    | set the state to off.  Otherwise, set it to on.                   |
    \*-----------------------------------------------------------------*/
    command["id"]               = 1;
    command["method"]           = "set_power";
    command["params"][0]        = power ? "on" : "off";
    command["params"][1]        = "sudden";
    command["params"][2]        = transition_time;
    command["params"][3]        = 2;;
    command["token"] = token;

    /*-----------------------------------------------------------------*\
    | Convert the JSON object to a string and write it                  |
    \*-----------------------------------------------------------------*/
    std::string command_str     = command.dump().append("\r\n");

    try
    {
        port.udp_write((char*)command_str.c_str(), (int)command_str.length());
        last_command_time = std::chrono::steady_clock::now();
        current_power_state = power;
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("[YeelightController] An error occurred while setting power: %s", e.what());
    }
}

void YeelightController::SetColor(unsigned char red, unsigned char green, unsigned char blue)
{
    if (!session_active)
    {
        LOG_ERROR("[YeelightController] Session inactive. Reinitializing...");
        StartUDPSession();
    }
    json command;

    /*-----------------------------------------------------------------*\
    | Yeelight doesn't seem to support proper RGB, it just uses RGB to  |
    | calculate hue and saturation.  It doesn't affect brightness.  To  |
    | work around this, determine the highest value and scale to 100 to |
    | use as brightness                                                 |
    \*-----------------------------------------------------------------*/
    float bright = red;

    if(green > bright)
    {
        bright          = green;
    }

    if(blue > bright)
    {
        bright          = blue;
    }

    bright = (100.0f * (bright / 255.0f));

    if (bright == 0)
    {
        SetPower(false); // Turn off the light with transition time
        return;
    }
    else
    {
        SetPower(); // Turn on the light with transition time if needed
        // SetBrightness(static_cast<int>(bright), 50); // Set brightness level based on color intensity
    }

    /*-----------------------------------------------------------------*\
    | Calculate the RGB field as 0x00RRGGBB                             |
    \*-----------------------------------------------------------------*/
    unsigned int rgb = (red << 16) | (green << 8) | (blue << 0);

    /*-----------------------------------------------------------------*\
    | Because of Yeelight's weird quirks with true RGB, we have to use  |
    | the Color Flow option but configure only one frame.  Because the  |
    | set_cf option provides both RGB and brightness in one command, it |
    | allows better RGB control than the set_rgb function.              |
    \*-----------------------------------------------------------------*/
    std::string cf = "50,1," + std::to_string(rgb) +"," + std::to_string((int)bright);

    /*-----------------------------------------------------------------*\
    | Fill in the set_rgb command with the color.                       |
    \*-----------------------------------------------------------------*/
    command["id"]               = 1;
    command["method"] = "set_rgb";
    command["params"] = { rgb, "sudden", 0 };
    command["token"] = token;

    /*-----------------------------------------------------------------*\
    | Convert the JSON object to a string and write it                  |
    \*-----------------------------------------------------------------*/
    std::string command_str     = command.dump().append("\r\n");

    try
    {
        port.udp_write((char*)command_str.c_str(), (int)command_str.length());
        last_command_time = std::chrono::steady_clock::now();
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("[YeelightController] An error occurred while setting color: %s", e.what());
    }
}
void YeelightController::SetBrightness(int brightness, int transition_time)
{
    if (brightness < 0 || brightness > 100) {
        LOG_ERROR("[YeelightController] Invalid brightness value: %d. Must be between 0 and 100.", brightness);
        return;
    }
    if (!session_active)
    {
        LOG_ERROR("[YeelightController] Session inactive. Reinitializing...");
        StartUDPSession();
    }

    json command;

    command["id"] = 1;
    command["method"] = "set_bright";
    command["params"] = { brightness, "smooth", transition_time };
    command["token"] = token;

    std::string command_str = command.dump().append("\r\n");

    try
    {
        port.udp_write((char*)command_str.c_str(), (int)command_str.length());
        last_command_time = std::chrono::steady_clock::now();
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("[YeelightController] An error occurred while setting brightness: %s", e.what());
    }
}
