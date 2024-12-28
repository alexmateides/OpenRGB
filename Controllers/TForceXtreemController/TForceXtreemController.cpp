/*---------------------------------------------------------*\
| TForceXtreemController.cpp                                |
|                                                           |
|   Driver for T-Force XTreem DRAM                          |
|                                                           |
|   Milan Cermak (krysmanta)                    28 Dec 2024 |
|                                                           |
|   This file is part of the OpenRGB project                |
|   SPDX-License-Identifier: GPL-2.0-only                   |
\*---------------------------------------------------------*/

#include <cstring>
#include "TForceXtreemController.h"
#include "LogManager.h"

TForceXtreemController::TForceXtreemController(i2c_smbus_interface *bus, ene_dev_id dev)
{
    this->bus           = bus;
    this->dev           = dev;
}

TForceXtreemController::~TForceXtreemController()
{
    delete interface;
}

std::string TForceXtreemController::GetDeviceLocation()
{
    std::string return_string = interface->GetLocation();

    char addr[5];
    snprintf(addr, 5, "0x%02X", dev);
    return_string.append(", address ");
    return_string.append(addr);

    return(return_string);
}

unsigned int TForceXtreemController::GetLEDCount(unsigned int cfg_zone)
{
    return(XTREEM_LED_COUNT);
}

unsigned char TForceXtreemController::GetLEDRed(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_DIRECT_COLORS + ( 3 * led )));
}

unsigned char TForceXtreemController::GetLEDGreen(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_DIRECT_COLORS + ( 3 * led ) + 2));
}

unsigned char TForceXtreemController::GetLEDBlue(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_DIRECT_COLORS + ( 3 * led ) + 1));
}

unsigned char TForceXtreemController::GetLEDRedEffect(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_EFFECT_COLORS + ( 3 * led )));
}

unsigned char TForceXtreemController::GetLEDGreenEffect(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_EFFECT_COLORS + ( 3 * led ) + 2));
}

unsigned char TForceXtreemController::GetLEDBlueEffect(unsigned int led)
{
    return(ENERegisterRead(XTREEM_REG_EFFECT_COLORS + ( 3 * led ) + 1));
}

void TForceXtreemController::SetAllColorsDirect(RGBColor* colors)
{
    unsigned char* color_buf   = new unsigned char[led_count * 3];
    unsigned int   bytes_sent  = 0;

    for(unsigned int i = 0; i < (led_count * 3); i += 3)
    {
        color_buf[i + 0] = RGBGetRValue(colors[i / 3]);
        color_buf[i + 1] = RGBGetBValue(colors[i / 3]);
        color_buf[i + 2] = RGBGetGValue(colors[i / 3]);
    }

    while(bytes_sent < (led_count * 3))
    {
        ENERegisterWriteBlock(XTREEM_REG_COLORS_DIRECT + bytes_sent, &color_buf[bytes_sent], 3);

        bytes_sent += bytes_to_send;
    }

    delete[] color_buf;
}

void TForceXtreemController::SetAllColorsEffect(RGBColor* colors)
{
    unsigned char* color_buf   = new unsigned char[led_count * 3];
    unsigned int   bytes_sent  = 0;

    for(unsigned int i = 0; i < (led_count * 3); i += 3)
    {
        color_buf[i + 0] = RGBGetRValue(colors[i / 3]);
        color_buf[i + 1] = RGBGetBValue(colors[i / 3]);
        color_buf[i + 2] = RGBGetGValue(colors[i / 3]);
    }

    while(bytes_sent < (led_count * 3))
    {
        ENERegisterWriteBlock(XTREEM_REG_COLORS_EFFECT + bytes_sent, &color_buf[bytes_sent], 3);

        bytes_sent += bytes_to_send;
    }

    ENERegisterWrite(XTREEM_REG_APPLY, XTREEM_APPLY_VAL);

    delete[] color_buf;
}


void TForceXtreemController::SetDirect(unsigned char direct)
{
    ENERegisterWrite(XTREEM_REG_DIRECT, direct);
    ENERegisterWrite(XTREEM_REG_APPLY, XTREEM_APPLY_VAL);
}

void TForceXtreemController::SetLEDColorDirect(unsigned int led, unsigned char red, unsigned char green, unsigned char blue)
{
    unsigned char colors[3] = { red, blue, green };

    ENERegisterWriteBlock(XTREEM_REF_COLORS_DIRECT + ( 3 * led ), colors, 3);
}

void TForceXtreemController::SetLEDColorEffect(unsigned int led, unsigned char red, unsigned char green, unsigned char blue)
{
    unsigned char colors[3] = { red, blue, green };

    ENERegisterWriteBlock(XTREEM_REG_COLORS_EFFECT + (3 * led), colors, 3);

    ENERegisterWrite(XTREEM_REG_APPLY, XTREEM_APPLY_VAL);
}

void TForceXtreemController::SetMode(unsigned char mode, unsigned char speed, unsigned char direction)
{
    ENERegisterWrite(XTREEM_REG_MODE,      mode);
    ENERegisterWrite(XTREEM_REG_SPEED,     speed);
    ENERegisterWrite(XTREEM_REG_DIRECTION, direction);
    ENERegisterWrite(XTREEM_REG_APPLY,     XTREEM_APPLY_VAL);
}

unsigned char TForceXtreemController::ENERegisterRead(ene_register reg)
{
    //Write ENE register
    bus->i2c_smbus_write_word_data(dev, 0x00, ((reg << 8) & 0xFF00) | ((reg >> 8) & 0x00FF));

    //Read ENE value
    return(bus->i2c_smbus_read_byte_data(dev, 0x81));
}

void TForceXtreemController::ENERegisterWrite(ene_register reg, unsigned char val)
{
    //Write ENE register
    bus->i2c_smbus_write_word_data(dev, 0x00, ((reg << 8) & 0xFF00) | ((reg >> 8) & 0x00FF));

    //Write ENE value
    bus->i2c_smbus_write_byte_data(dev, 0x01, val);
}

void TForceXtreemController::ENERegisterWriteBlock(ene_register reg, unsigned char * data, unsigned char sz)
{
    //Write ENE register
    bus->i2c_smbus_write_word_data(dev, 0x00, ((reg << 8) & 0xFF00) | ((reg >> 8) & 0x00FF));

    //Write ENE block data
    bus->i2c_smbus_write_block_data(dev, 0x03, sz, data);
}
