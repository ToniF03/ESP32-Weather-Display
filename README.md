# ESP32 Weather Display

An ESP32-based e-paper weather display built with PlatformIO and Arduino. The firmware fetches current weather, hourly forecast data, UV index, and time information, then renders the results on a 7.5-inch tri-color e-paper display.

## Features

- Current weather conditions from OpenWeatherMap
- Hourly forecast view with temperature and precipitation data
- UV index, humidity, visibility, sunrise, and sunset information
- Wind direction, wind speed, and gust indicators
- Battery monitoring through an ADS1115 ADC
- Wi-Fi connectivity and NTP time synchronization
- Telegram integration support through CTBot
- Low-power deep-sleep handling for battery-powered operation

## Hardware

This project is built for an ESP32 DoIT DevKit V1 with a 7.5-inch GxEPD2 tri-color e-paper display.

The current firmware also uses:

- ADS1115 analog-to-digital converter for battery measurement
- Wi-Fi for weather and time updates
- Optional Telegram notification support

## Requirements

- [PlatformIO](https://platformio.org/)
- An ESP32 development board
- Compatible e-paper display supported by GxEPD2
- OpenWeatherMap API key
- Wi-Fi credentials
- Telegram bot token if Telegram features are enabled

## Configuration

Before building, add your local secrets and API values in `include/resources/credentials.h`.

The firmware expects values similar to:

- `WIFI_SSID`
- `WIFI_PASSWORD`
- `OPENWEATHERMAP_KEY`
- `TELEGRAM_KEY`

## Build and Upload

1. Open the project in VS Code with PlatformIO installed.
2. Update the credentials file.
3. Build and upload the firmware to the ESP32 board.

## Acknowledgments

The design is fully inspired by the GitHub user [lmarzen](https://github.com/lmarzen).

## License

See [LICENSE](LICENSE) for licensing information.
