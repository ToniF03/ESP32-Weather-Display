/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Parser for OpenWeatherMap OneCall 4.0 API responses.
 */

#pragma once

#include <ArduinoJson.h> // JSON parsing for API responses
#include "OpenWeatherMapClient.h"
#include "models/dailyForecast.h"
#include "models/currentForecast.h"
#include "models/quarterHourForecast.h"

class OpenWeatherMapParser
{
public:
    explicit OpenWeatherMapParser(const String apiKey, const String latitude, const String longitude, const String units = "metric", const String lang = "en");
    DailyForecast *parseDailyForecast();
    CurrentForecast *parseCurrentWeatherData();
    QuarterHourForecast *parseQuarterHourlyForecastData();
private:
    OpenWeatherMapClient client;    
};