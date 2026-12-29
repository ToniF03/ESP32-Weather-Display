/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Implementation of the OpenWeatherMapParser class for parsing OpenWeatherMap OneCall 4.0 API responses.
 */

#include "OpenWeatherMapParser.h"

/**
 * @brief Constructs an OpenWeatherMapParser object with the specified API key, latitude, longitude, units, and language.
 * @param apiKey The OpenWeatherMap API key.
 * @param latitude The latitude for the weather data.
 * @param longitude The longitude for the weather data.
 * @param units The units for temperature (default is "metric").
 * @param lang The language for the response (default is "en").
 */
OpenWeatherMapParser::OpenWeatherMapParser(const String apiKey, const String latitude, const String longitude, const String units, const String lang)
    : client(apiKey, latitude, longitude, units, lang) {

}

/**
 * @brief Parses the daily forecast data from the OpenWeatherMap API.
 * @return A pointer to an array of DailyForecast objects, or nullptr if parsing fails.
 */
DailyForecast *OpenWeatherMapParser::parseDailyForecast() {
    DailyForecast *forecast = new DailyForecast[5];
    String response = client.getDailyForecastData();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
    if (error)
    {
        Serial.println("[!] Error occurred while fetching the daily forecast: " + String(error.c_str()));
        return nullptr;
    }

    for (int i = 1; i <= 5; i++) {
        forecast[i - 1].temperatureMin = doc["data"][i]["temp"]["min"].as<float>();
        forecast[i - 1].temperatureMax = doc["data"][i]["temp"]["max"].as<float>();
        forecast[i - 1].weatherConditionId = doc["data"][i]["weather"][0]["id"].as<int>();
        forecast[i - 1].windSpeed = doc["data"][i]["wind_speed"].as<float>();
        forecast[i - 1].cloudCoverage = doc["data"][i]["clouds"].as<float>();
    }

    return forecast;
}