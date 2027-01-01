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
    : client(apiKey, latitude, longitude, units, lang)
{
}

/**
 * @brief Parses the daily forecast data from the OpenWeatherMap API.
 * @return A pointer to an array of DailyForecast objects, or nullptr if parsing fails.
 */
DailyForecast *OpenWeatherMapParser::parseDailyForecast()
{
    DailyForecast *forecast = new DailyForecast[5];
    String response = client.getDailyForecastData();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
    if (error)
    {
        Serial.println("[!] Error occurred while fetching the daily forecast: " + String(error.c_str()));
        return nullptr;
    }

    for (int i = 1; i <= 5; i++)
    {
        forecast[i - 1].temperatureMin = doc["data"][i]["temp"]["min"].as<float>();
        forecast[i - 1].temperatureMax = doc["data"][i]["temp"]["max"].as<float>();
        forecast[i - 1].weatherConditionId = doc["data"][i]["weather"][0]["id"].as<int>();
        forecast[i - 1].windSpeed = doc["data"][i]["wind_speed"].as<float>();
        forecast[i - 1].cloudCoverage = doc["data"][i]["clouds"].as<float>();
    }

    return forecast;
}

CurrentForecast *OpenWeatherMapParser::parseCurrentWeatherData()
{
    CurrentForecast *forecast = new CurrentForecast();
    String response = client.getCurrentWeatherData();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);
    if (error)
    {
        Serial.println("[!] Error occurred while fetching the current forecast: " + String(error.c_str()));
        return nullptr;
    }

    forecast->temp = doc["data"][0]["temp"].as<float>();
    forecast->feelsLike = doc["data"][0]["feels_like"].as<float>();
    forecast->weatherConditionId = doc["data"][0]["weather"][0]["id"].as<int>();
    forecast->weatherDescription = doc["data"][0]["weather"][0]["description"].as<String>();
    forecast->clouds = doc["data"][0]["clouds"].as<int>();
    forecast->wind_speed = doc["data"][0]["wind_speed"].as<float>();
    forecast->wind_gust = doc["data"][0]["wind_gust"].as<float>();
    forecast->wind_deg = doc["data"][0]["wind_deg"].as<int>();
    forecast->humidity = doc["data"][0]["humidity"].as<int>();
    forecast->sunriseEpochTime = doc["data"][0]["sunrise"].as<time_t>();
    forecast->sunsetEpochTime = doc["data"][0]["sunset"].as<time_t>();
    forecast->visibility = doc["data"][0]["visibility"].as<float>() / 1000;

    return forecast;
}

QuarterHourForecast *OpenWeatherMapParser::parseQuarterHourlyForecastData()
{
    QuarterHourForecast *forecast = new QuarterHourForecast[96];
    String response = client.getQuarterHourlyForecastData();

    int index = 0;

    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, response);

    if (error)
    {
        Serial.println("[!] Error occurred while fetching the quarter-hour forecast: " + String(error.c_str()));
        return nullptr;
    }

    for (int i = 0; i < 50; i++)
    {
        forecast[i].temp = doc["data"][i]["temp"].as<float>();
        forecast[i].pop = doc["data"][i]["pop"].as<float>();
        index++;
    }

    String newLink = doc["next"].as<String>();
    newLink.replace("http:", "https:");
    Serial.println("[DEBUG] Fetching second quarter-hour forecast data: " + newLink);
    response = client.receiveData(newLink.c_str());
    error = deserializeJson(doc, response);
    if (error)
    {
        Serial.println("[!] Error occurred while fetching the second quarter-hour forecast: " + String(error.c_str()));
        return nullptr;
    }
    for (int i = 0; i < 46; i++)
    {
        forecast[index].temp = doc["data"][i]["temp"].as<float>();
        forecast[index].pop = doc["data"][i]["pop"].as<float>();
        index++;
    }
    return forecast;
}