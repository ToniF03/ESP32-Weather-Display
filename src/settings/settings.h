/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Application settings and language configuration for the ESP32 Weather display
 */

#pragma once

enum class Language
{
    English,
    German,
    Russian
};

enum class Units
{
    Metric,
    Imperial
};

class Settings
{
public:
    static Language language;
    static char Longitude[12];
    static char Latitude[12];
    static Units units;
};