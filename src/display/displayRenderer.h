/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Display renderer interface for the ESP32 Weather Display project
 */

#pragma once

#include <resources/icons/icons.h>
#include <resources/fonts/fonts.h>

#include "config/displayConfig.h"
#include "config/layout.h"
#include "config/pins.h"
#include "i18n/i18n.h"
#include "models/deviceInformation.h"

#include "dithering.h"

class DisplayRenderer
{
public:
    explicit DisplayRenderer();
    
    void drawDemo();
    void drawConnectionError();
    void drawFetchingError();
    void init(const int rotation, const uint16_t textColor);
    void hibernate();

private:
    DisplayConfig::DisplayType _display;

    Dithering _dithering;
    void drawFooter(const DeviceInformation &deviceInformation);
};