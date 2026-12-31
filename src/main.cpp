/*
 * Created on: 2026-12-27
 * Author(s): Toni Fey
 * License: MIT
 * Description: Main application for the ESP32 Weather Display
 */

#include <ArduinoJson.h>
#include <Adafruit_GFX.h>
#include <resources/credentials.h>

#include "config/displayConfig.h"
#include "display/displayRenderer.h"
#include "config/timeConfig.h"
#include "WiFiManager/WiFiManager.h"
#include "time/TimeManager.h"
#include "models/dailyForecast.h"
#include "OpenWeatherMap/OpenWeatherMapParser.h"

DailyForecast *dailyForecast;
CurrentForecast *currentForecast;
QuarterHourForecast *quarterHourForecast;
DeviceInformation deviceInformation;
DisplayRenderer renderer;
OpenWeatherMapParser owmParser(
    OPENWEATHERMAP_KEY,
    Settings::Latitude,
    Settings::Longitude,
    Settings::Unit(),
    Settings::LanguageCode());
Settings settings{};
WiFiManager wifimg;

/**
 * Put the ESP32 into deep sleep mode to save power
 * Wakes up after 1 hour to refresh the display
 */
void goDeepSleep()
{
  renderer.hibernate();
  // Go to deep sleep for the configured time period
  esp_sleep_enable_timer_wakeup(TimeConfig::SleepTime);
  Serial.println("[✓] ESP goes to deep sleep now");
  Serial.flush();
  esp_deep_sleep_start();
}

/**
 * Setup function - runs once at startup
 * Initializes display, connects to WiFi, fetches Weather data,
 * renders the display, and enters deep sleep
 */
void setup()
{
  Serial.begin(115200);
  Serial.println();
  Serial.flush();
  delay(10);

  renderer.init(0, GxEPD_BLACK);

  if (!wifimg.init())
  {
    Serial.println("[!] WiFi connection failed");
    renderer.drawConnectionError();
    goDeepSleep();
  }

  deviceInformation.WiFi_Strength = wifimg.RSSI();
  deviceInformation.WiFi_Description = wifimg.getWiFidesc();

  deviceInformation.settings = &settings;
  Serial.println("[✓] Successfully linked settings to device information");

  if (!deviceInformation.timeManager.begin())
  {
    Serial.println("[!] Time synchronization failed");
    renderer.drawFailedTimeFetch();
    goDeepSleep();
  }
  strcpy(deviceInformation.time_string, deviceInformation.timeManager.getFormattedDateTime().c_str());
  deviceInformation.weekday = deviceInformation.timeManager.getWeekday();
  char *weekday;
  switch (deviceInformation.weekday)
  {
  case 0:
    weekday = "Sunday";
    break;
  case 1:
    weekday = "Monday";
    break;
  case 2:
    weekday = "Tuesday";
    break;
  case 3:
    weekday = "Wednesday";
    break;
  case 4:
    weekday = "Thursday";
    break;
  case 5:
    weekday = "Friday";
    break;
  case 6:
    weekday = "Saturday";
    break;
  default:
    weekday = "Unknown";
    break;
  }
  Serial.println("[✓] Time synchronized successfully: " + String(weekday) + ", " + deviceInformation.timeManager.getFormattedDateTime());

  dailyForecast = owmParser.parseDailyForecast();
  if (dailyForecast == nullptr)
  {
    renderer.drawFetchingError();
    goDeepSleep();
  }
  Serial.println("[✓] Successfully fetched daily forecast data from OpenWeatherMap API");

  currentForecast = owmParser.parseCurrentWeatherData();
  if (currentForecast == nullptr)
  {
    renderer.drawFetchingError();
    goDeepSleep();
  }
  Serial.println("[✓] Successfully fetched current forecast data from OpenWeatherMap API");

  quarterHourForecast = owmParser.parseQuarterHourlyForecastData();
  if (quarterHourForecast == nullptr)
  {
    renderer.drawFetchingError();
    goDeepSleep();
  }
  Serial.println("[✓] Successfully fetched quarter-hourly forecast data from OpenWeatherMap API");

  Serial.print("[*] Rendering dashboard on display\r");
  renderer.drawDashboard(dailyForecast, currentForecast, quarterHourForecast, deviceInformation);
  Serial.println("[✓] Dashboard rendered successfully");

  goDeepSleep();
}

/**
 * Loop function - runs repeatedly after setup
 * In this application, it is not used since the device enters deep sleep after setup
 */
void loop()
{
}