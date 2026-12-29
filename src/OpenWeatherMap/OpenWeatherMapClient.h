/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Client for fetching weather data from OpenWeatherMap using OneCall 4.0 API.
 */

#include <Arduino.h>
#include <HTTPClient.h>       // HTTP client for API calls
#include <WiFiClientSecure.h> // Secure HTTPS client
#include <models/HTTPHeader.h>

#pragma once

class OpenWeatherMapClient
{
public:
    OpenWeatherMapClient(const String apiKey, const String latitude, const String longitude, const String units = "metric", const String lang = "en");
    String getDailyForecastData();
    String getCurrentWeatherData();
    String getQuarterHourlyForecastData();
    String receiveData(const char *URL);

private:
    const char *dailyForecastURL = "https://api.openweathermap.org/data/4.0/onecall/timeline/1day?";
    const char *currentWeatherURL = "https://api.openweathermap.org/data/4.0/onecall/current?";
    const char *quarterHourlyForecastURL = "https://api.openweathermap.org/data/4.0/onecall/timeline/15min?";
    String _apiKey;
    String _latitude;
    String _longitude;
    String _units;
    String _lang;
    String _parameters;
};