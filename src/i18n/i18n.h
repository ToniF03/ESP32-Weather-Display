/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Internationalization string selection for the ESP32 Weather Display.
 */

#pragma once

#include "../settings/settings.h"
#include "en.h"
#include "de.h"
#include "ru.h"

inline const Strings& getStrings()
{
    switch (Settings::language)
    {
        case Language::German:
            return German;

        case Language::Russian:
            return Russian;

        case Language::English:
        default:
            return English;
    }
}

inline const char* getWeekday(int weekday)
{
    switch (weekday)
    {
        case 0:
            return getStrings().sunday;
        case 1:
            return getStrings().monday;
        case 2:
            return getStrings().tuesday;
        case 3:
            return getStrings().wednesday;
        case 4:
            return getStrings().thursday;
        case 5:
            return getStrings().friday;
        case 6:
            return getStrings().saturday;
        default:
            return getStrings().sunday; // Default to Sunday if invalid
    }
}