/*
 * Created on: 2026-07-25
 * Author(s): Toni Fey
 * License: MIT
 * Description: Manages NTP synchronization, local time retrieval and
 *              formatted date/time strings for the ESP32 application.
 */

#pragma once

#include <Arduino.h>
#include <time.h>

#include "../config/timeConfig.h"

class TimeManager
{
public:
    bool begin();
    bool isSynchronized() const;
    bool isGermanSummerTime() const;
    struct tm getLocalTime() const;
    String getFormattedDate() const;
    String getFormattedTime() const;
    String getFormattedDateTime() const;
    uint64_t getSleepDurationUs() const;
    uint8_t getWeekday() const;
    uint16_t getYear() const;
    uint8_t getMonth() const;
    uint8_t getDay() const;
    uint8_t getHour() const;
    uint8_t getMinute() const;
    uint8_t getSecond() const;

private:
    bool _synchronized = false;
};