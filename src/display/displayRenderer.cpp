/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Rendering logic for the ESP32 Weather Display project
 */
#include "displayRenderer.h"

DisplayRenderer::DisplayRenderer()
    : _display(DisplayConfig::DisplayModel(Pins::CS, Pins::DC, Pins::RST, Pins::BSY)),
      _dithering(_display)
{
}

void DisplayRenderer::init(const int rotation,
                           const uint16_t textColor)
{
    _display.init();
    _display.setRotation(rotation);
    _display.setTextColor(textColor);
    _display.firstPage();
}

void DisplayRenderer::drawDemo()
{
    _display.firstPage();
    do {
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(_display.width() / 3, 0, _display.width() / 3, _display.height(), GxEPD_RED);
        _display.fillRect(_display.width() / 3 * 2, 0, _display.width() / 3, _display.height(), GxEPD_BLACK);
    } while (_display.nextPage());
}

void DisplayRenderer::drawConnectionError()
{
    _display.setFont(&Roboto_Regular_11pt8b);
    do
    {
        _display.clearScreen();
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(302, 142, 196, 196, GxEPD_BLACK);
        _dithering.fillGrayRect(430, 142, 68, 98, 7);
        _display.drawBitmap(302, 142, wifi_x_196x196, 196, 196, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        String splitString;
        // TODO: Split the WiFi Connection string by the middle of the number of spaces
        _display.getTextBounds("WiFi Connection", 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 368); // 30 px top margin
        _display.print("WiFi Connection");

        _display.getTextBounds("failed", 0, 368 + tbh + 30, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print("failed");
    } while (_display.nextPage());
}

void DisplayRenderer::drawFetchingError()
{
    _display.setFont(&Roboto_Regular_11pt8b);
    do
    {
        _display.clearScreen();
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(302, 142, 196, 196, GxEPD_BLACK);
        _dithering.fillGrayRect(430, 142, 68, 98, 7);
        _display.drawBitmap(302, 142, wifi_x_196x196, 196, 196, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        String splitString;
        // TODO: Split the WiFi Connection string by the middle of the number of spaces
        _display.getTextBounds("Fetching data", 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 368); // 30 px top margin
        _display.print("Fetching data");

        _display.getTextBounds("failed", 0, 368 + tbh + 30, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print("failed");
    } while (_display.nextPage());
}

void DisplayRenderer::drawFooter(const DeviceInformation &deviceInformation)
{
    int16_t tbx, tby;
    uint16_t tbw, tbh;

    // Display current date and time in footer
    _display.getTextBounds(deviceInformation.time_string, 0, 0, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(795 - tbw, DisplayConfig::Height - tbh * 0.33);
    _display.print(deviceInformation.time_string);

    _display.fillRect(770 - tbw, 464, 16, 16, GxEPD_BLACK);
    _display.drawBitmap(770 - tbw, 464, wi_time_1_16x16, 16, 16, GxEPD_WHITE);

    // Display WiFi signal strength with appropriate icon
    _display.getTextBounds(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dbm)", 770 - tbw, DisplayConfig::Height, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(tbx - 10 - tbw, DisplayConfig::Height - tbh * 0.33);
    _display.print(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dBm)");
    _display.fillRect(tbx - 31 - tbw, 464, 16, 16, GxEPD_BLACK);

    if (deviceInformation.WiFi_Description == getStrings().excellent)
        _display.drawBitmap(tbx - 31 - tbw, 464, wifi_16x16, 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().good)
        _display.drawBitmap(tbx - 31 - tbw, 464, wifi_3_bar_16x16, 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().fair)
        _display.drawBitmap(tbx - 31 - tbw, 464, wifi_2_bar_16x16, 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().weak)
        _display.drawBitmap(tbx - 31 - tbw, 464, wifi_1_bar_16x16, 16, 16, GxEPD_WHITE);
}

void DisplayRenderer::hibernate() {
    _display.hibernate();
}