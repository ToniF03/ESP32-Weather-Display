/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Display configuration for the ESP32 Weather Display project — defines the
 *              e-paper display type alias and compile-time width/height constants.
 */

#pragma once

#include <Arduino.h>
#include <GxEPD2_3C.h>

#include "pins.h"

namespace DisplayConfig
{
    using DisplayType =
        GxEPD2_3C<GxEPD2_750c_Z08, GxEPD2_750c_Z08::HEIGHT / 2>;

    using DisplayModel = GxEPD2_750c_Z08;

    constexpr uint16_t Width = DisplayModel::WIDTH;
    constexpr uint16_t Height = DisplayModel::HEIGHT;
}