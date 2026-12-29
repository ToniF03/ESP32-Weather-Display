/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Rendering logic for the ESP32 Weather Display project
 */
#include "displayRenderer.h"
#include "displayAssets.h"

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
    Serial.println("[✓] Display initialized successfully");
}

void DisplayRenderer::drawDemo()
{
    _display.firstPage();
    do
    {
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(_display.width() / 3, 0, _display.width() / 3, _display.height(), GxEPD_RED);
        _display.fillRect(_display.width() / 3 * 2, 0, _display.width() / 3, _display.height(), GxEPD_BLACK);
    } while (_display.nextPage());
}

void DisplayRenderer::splitAtTwoThirdsOfSpaces(const String &text, String &firstPart, String &secondPart) const
{
    size_t spaceCount = 0;
    for (size_t i = 0; i < text.length(); ++i)
    {
        if (text[i] == ' ')
            ++spaceCount;
    }

    if (spaceCount == 0)
    {
        firstPart = text;
        secondPart = "";
        return;
    }

    size_t splitSpace = (spaceCount * 2) / 3;
    if (splitSpace == 0)
        splitSpace = 1;

    size_t splitIndex = 0;
    size_t spacesSeen = 0;
    for (; splitIndex < text.length(); ++splitIndex)
    {
        if (text[splitIndex] == ' ' && ++spacesSeen == splitSpace)
            break;
    }

    firstPart = text.substring(0, splitIndex);
    secondPart = text.substring(splitIndex + 1);
    firstPart.trim();
    secondPart.trim();
}

void DisplayRenderer::drawConnectionError()
{
    String firstPart;
    String secondPart;
    splitAtTwoThirdsOfSpaces(getStrings().wifiFailed, firstPart, secondPart);

    _display.firstPage();
    _display.setFont(DisplayAssets::robotoRegular11pt());
    do
    {
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(302, 142, 196, 196, GxEPD_BLACK);
        _display.fillRect(430, 142, 68, 98, GxEPD_RED);
        _display.drawBitmap(302, 142, DisplayAssets::wifiX196x196(), 196, 196, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        _display.getTextBounds(firstPart, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 368); // 30 px top margin
        _display.print(firstPart);

        _display.getTextBounds(secondPart, 0, 368 + tbh + 25, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print(secondPart);
    } while (_display.nextPage());
}

void DisplayRenderer::drawFetchingError()
{
    String firstPart;
    String secondPart;
    splitAtTwoThirdsOfSpaces(getStrings().fetchingFailed, firstPart, secondPart);

    _display.firstPage();
    _display.setFont(DisplayAssets::robotoRegular11pt());
    do
    {
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(302, 142, 196, 196, GxEPD_BLACK);
        _display.fillRect(375, 234, 50, 51, GxEPD_RED);
        _display.drawBitmap(302, 142, DisplayAssets::wiCloudDown_196x196(), 196, 196, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        _display.getTextBounds(firstPart, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 368); // 30 px top margin
        _display.print(firstPart);

        _display.getTextBounds(secondPart, 0, 368 + tbh + 25, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print(secondPart);
    } while (_display.nextPage());
}

void DisplayRenderer::drawLowBattery()
{
    String firstPart;
    String secondPart;
    splitAtTwoThirdsOfSpaces(getStrings().lowBattery, firstPart, secondPart);

    _display.firstPage();
    _display.setFont(DisplayAssets::robotoRegular11pt());
    do
    {
        _display.fillRoundRect(288, 184, 225, 112, 10, GxEPD_BLACK);
        _display.fillRoundRect(503, 220, 20, 40, 5, GxEPD_BLACK);
        _display.fillRoundRect(298, 194, 205, 92, 10, GxEPD_WHITE);
        _display.fillRoundRect(308, 204, 185, 72, 10, GxEPD_BLACK);
        fillPolygon(359, 306, 352, 306, 424, 178, 417, 178, GxEPD_WHITE);
        fillPolygon(425, 178, 440, 178, 360, 306, 375, 306, GxEPD_RED);

        _display.fillTriangle(376, 306, 383, 306, 441, 178, GxEPD_WHITE);
        _display.fillTriangle(448, 178, 383, 306, 441, 178, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        _display.getTextBounds(firstPart, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 350);
        _display.print(firstPart);

        _display.getTextBounds(secondPart, 0, 350 + tbh + 25, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print(secondPart);
    } while (_display.nextPage());
}

void DisplayRenderer::drawFailedTimeFetch()
{
    String firstPart;
    String secondPart;
    splitAtTwoThirdsOfSpaces(getStrings().failedTimeFetch, firstPart, secondPart);

    _display.setFont(DisplayAssets::robotoRegular11pt());
    do
    {
        _display.fillScreen(GxEPD_WHITE);
        _display.fillRect(302, 142, 196, 196, GxEPD_BLACK);
        _display.drawBitmap(302, 142, DisplayAssets::wiTime4196x196(), 196, 196, GxEPD_WHITE);

        int16_t tbx, tby;
        uint16_t tbw, tbh;
        _display.getTextBounds(firstPart, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), 368); // 30 px top margin
        _display.print(firstPart);
        _display.getTextBounds(secondPart, 0, 368 + tbh + 25, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(400 - (tbw / 2), tby);
        _display.print(secondPart);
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
    _display.drawBitmap(770 - tbw, 464, DisplayAssets::time16x16(), 16, 16, GxEPD_WHITE);

    // Display WiFi signal strength with appropriate icon
    _display.getTextBounds(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dbm)", 770 - tbw, DisplayConfig::Height, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(tbx - 10 - tbw, DisplayConfig::Height - tbh * 0.33);
    _display.print(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dBm)");
    _display.fillRect(tbx - 31 - tbw, 464, 16, 16, GxEPD_BLACK);

    if (deviceInformation.WiFi_Description == getStrings().excellent)
        _display.drawBitmap(tbx - 31 - tbw, 464, DisplayAssets::wifi16x16(), 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().good)
        _display.drawBitmap(tbx - 31 - tbw, 464, DisplayAssets::wifi3Bar16x16(), 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().fair)
        _display.drawBitmap(tbx - 31 - tbw, 464, DisplayAssets::wifi2Bar16x16(), 16, 16, GxEPD_WHITE);
    else if (deviceInformation.WiFi_Description == getStrings().weak)
        _display.drawBitmap(tbx - 31 - tbw, 464, DisplayAssets::wifi1Bar16x16(), 16, 16, GxEPD_WHITE);
}

void DisplayRenderer::fillPolygon(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t x4, int16_t y4, uint16_t color)
{
    _display.fillTriangle(x1, y1, x2, y2, x3, y3, color);
    _display.fillTriangle(x2, y2, x3, y3, x4, y4, color);
}

void DisplayRenderer::hibernate()
{
    _display.hibernate();
}