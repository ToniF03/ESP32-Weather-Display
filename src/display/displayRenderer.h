/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Display renderer interface for the ESP32 Weather Display project
 */

#pragma once

#include "config/displayConfig.h"
#include "config/layout.h"
#include "config/pins.h"
#include "i18n/i18n.h"
#include "models/deviceInformation.h"
#include "models/dailyForecast.h"
#include "models/quarterHourForecast.h"
#include "models/currentForecast.h"
#include <resources/icons/icons_96x96.h>

#include <resources/fonts/fonts.h>

#include "dithering.h"

class DisplayRenderer
{
public:
    explicit DisplayRenderer();

    void drawDemo();
    void drawConnectionError();
    void drawFetchingError();
    void drawLowBattery();
    void drawFailedTimeFetch();
    void drawDashboard(DailyForecast *dailyForecast, CurrentForecast *currentForecast, QuarterHourForecast *quarterHourlyForecast, DeviceInformation &deviceInformation);
    void drawDiagram(QuarterHourForecast *quarterHourlyForecast, float minTemperature, float maxTemperature, DeviceInformation &deviceInformation);
    void drawDailyForecast(DailyForecast *dailyForecast, DeviceInformation &deviceInformation);
    void init(const int rotation, const uint16_t textColor);
    void hibernate();

private:
    DisplayConfig::DisplayType _display;

    Dithering _dithering;
    const uint8_t *getForecastBitmap96(int id, float clouds, float wind_speed);
    void splitAtTwoThirdsOfSpaces(const String &text, String &firstPart, String &secondPart) const;
    void fillPolygon(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t x4, int16_t y4, uint16_t color);
    void drawFooter(const DeviceInformation &deviceInformation);
};