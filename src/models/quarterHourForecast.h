/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Model for representing a quarter-hourly weather forecast.
 */

#pragma once

#include <Arduino.h>

struct QuarterHourForecast {
    float temp;       /**< Temperature at the quarter-hour interval */
    float pop;        /**< Probability of precipitation at the quarter-hour interval */
};