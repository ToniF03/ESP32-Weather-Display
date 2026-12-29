/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Declaration of localized string identifiers used by the ESP32
 *              Weather Display and status screens (i18n strings).
 */

#pragma once

struct Strings
{
    const char* languageCode;

    const char* english;
    const char* german;
    const char* russian;

    const char* wifiFailed;
    const char* fetchingFailed;
    const char* lowBattery;
    const char* failedTimeFetch;

    const char* monday;
    const char* tuesday;
    const char* wednesday;
    const char* thursday;
    const char* friday;
    const char* saturday;
    const char* sunday;

    const char* excellent;
    const char* good;
    const char* fair;
    const char* weak;
    const char* noConnection;
};