/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Model for the current weather forecast data.
 */

#pragma once

#include <Arduino.h>

/**
 * Struct representing the current weather forecast data.
 * Contains temperature, feels like temperature, minimum and maximum temperatures,
 * pressure, humidity, wind speed, wind gust, wind direction, cloud cover, and UV index.
 */
struct CurrentForecast
{
    float temp;
    float feelsLike;
    int weatherConditionId;
    String weatherDescription;
    int clouds;
    float wind_speed;
    float wind_gust;
    int wind_deg;
    int humidity;
    time_t sunriseEpochTime;
    time_t sunsetEpochTime;
    float visibility;
};