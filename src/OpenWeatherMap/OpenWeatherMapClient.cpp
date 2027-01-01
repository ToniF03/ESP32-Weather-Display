/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Client for fetching weather data from OpenWeatherMap
 */
#include "OpenWeatherMapClient.h"

/**
 * Constructor for OpenWeatherMapClient
 * @param apiKey OpenWeatherMap OneCall 4.0 API key
 * @param latitude Latitude of the location
 * @param longitude Longitude of the location
 * @param units Units for temperature (default: "metric")
 * @param lang Language for weather descriptions (default: "en")
 */
OpenWeatherMapClient::OpenWeatherMapClient(const String apiKey, const String latitude, const String longitude, const String units, const String lang)
    : _apiKey(apiKey), _latitude(latitude), _longitude(longitude), _units(units), _lang(lang)
{
    _parameters = "lat=" + _latitude + "&lon=" + _longitude + "&units=" + _units + "&lang=" + _lang + "&appid=" + _apiKey;
}

/**
 * Fetch daily forecast data from OpenWeatherMap OneCall 4.0 API
 * @return JSON response as a String, or empty string on failure
 */
String OpenWeatherMapClient::getDailyForecastData()
{
    String url = String(dailyForecastURL) + _parameters;
    return receiveData(url.c_str());
}

/**
 * Fetch current weather data from OpenWeatherMap OneCall 4.0 API
 * @return JSON response as a String, or empty string on failure
 */
String OpenWeatherMapClient::getCurrentWeatherData()
{
    String url = String(currentWeatherURL) + _parameters;
    return receiveData(url.c_str());
}

/**
 * Fetch quarterly hourly forecast data from OpenWeatherMap OneCall 4.0 API
 * @return JSON response as a String, or empty string on failure
 */
String OpenWeatherMapClient::getQuarterHourlyForecastData()
{
    String url = String(quarterHourlyForecastURL) + _parameters;
    Serial.println("[DEBUG] Fetching quarterly hourly forecast data: " + url);
    return receiveData(url.c_str());
}

/**
 * Fetch data from a given URL using HTTPS
 * @param URL The HTTPS URL to fetch data from
 * @return Response payload as a String, or empty string on failure
 */
String OpenWeatherMapClient::receiveData(const char *URL)
{
    String response;
    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient https;

    if (https.begin(client, URL))
    {                               // Use the secure client
        int httpCode = https.GET(); // Perform the GET request

        if (httpCode > 0)
        {
            if (httpCode == HTTP_CODE_OK)
            {
                Serial.printf("[HTTPS] GET request successful, HTTP code: %d\n", httpCode);
                response = https.getString();
            }
            else
            {
                Serial.printf("[HTTPS] GET request failed with HTTP code: %d\n", httpCode);
            }
        }
        else
        {
            Serial.printf("[HTTPS] GET failed, error: %s\n", https.errorToString(httpCode).c_str());
        }

        https.end(); // Free resources
    }
    else
    {
        Serial.println("[HTTPS] Unable to connect");
    }
    return response;
}