/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Model for representing a daily weather forecast.
 */

#pragma once

#include <Arduino.h>

/**
 * @brief A structure to represent a daily weather forecast.
 */
struct DailyForecast {
    float temperatureMin;   /**< Minimum temperature for the day */
    float temperatureMax;   /**< Maximum temperature for the day */
    int weatherConditionId; /**< Weather condition ID (e.g., 800 for clear sky) */
    float windSpeed;         /**< Average wind speed for the day */
    float cloudCoverage;     /**< Average cloud coverage percentage for the day */
};