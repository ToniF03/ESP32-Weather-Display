/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Rendering logic for the ESP32 Weather Display project
 */
#include "displayRenderer.h"
#include "displayAssets.h"
#include "constrainedSpline.h"

namespace
{
void smoothSeriesForDisplay(const float *values, float *smoothedValues, const int count)
{
    if (count <= 0)
        return;
    if (count == 1)
    {
        smoothedValues[0] = values[0];
        return;
    }

    constexpr int weights[] = {1, 4, 6, 4, 1};
    smoothedValues[0] = values[0];
    smoothedValues[count - 1] = values[count - 1];
    for (int i = 1; i < count - 1; ++i)
    {
        float weightedValue = 0.0f;
        for (int offset = -2; offset <= 2; ++offset)
        {
            int sampleIndex = i + offset;
            if (sampleIndex < 0)
                sampleIndex = 0;
            else if (sampleIndex >= count)
                sampleIndex = count - 1;
            weightedValue += weights[offset + 2] * values[sampleIndex];
        }
        smoothedValues[i] = weightedValue / 16.0f;
    }
}
}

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

void DisplayRenderer::drawDashboard(DailyForecast *dailyForecast, CurrentForecast *currentForecast, QuarterHourForecast *quarterHourlyForecast, DeviceInformation &deviceInformation)
{
    float minTemperature, maxTemperature;
    minTemperature = currentForecast[0].temp;
    maxTemperature = currentForecast[0].temp;
    for (int i = 1; i < 96; i++)
    {
        if (quarterHourlyForecast[i].temp < minTemperature)
            minTemperature = quarterHourlyForecast[i].temp;
        if (quarterHourlyForecast[i].temp > maxTemperature)
            maxTemperature = quarterHourlyForecast[i].temp;
    }
    _display.firstPage();
    do
    {
        _display.fillScreen(GxEPD_WHITE);
        drawDiagram(quarterHourlyForecast, minTemperature, maxTemperature, deviceInformation);
        drawFooter(deviceInformation);
    } while (_display.nextPage());
}

void DisplayRenderer::drawDiagram(QuarterHourForecast *quarterHourlyForecast, float minTemperature, float maxTemperature, DeviceInformation &deviceInformation)
{
    _display.drawLine(389, 430, 389, 433, GxEPD_BLACK);
    _display.drawLine(389, 430, 765, 430, GxEPD_BLACK);
    _display.setFont(&Roboto_Regular_6pt8b);

    float passedHour = floor(deviceInformation.timeManager.getMinute() / 15.0);
    passedHour /= 4.0;
    passedHour = 1 - passedHour;
    int16_t tbx, tby;
    uint16_t tbw, tbh;

    // Build vertical grid lines and labels for the diagram
    for (int i = 0; i < 9; i++)
    {
        int16_t tbx, tby;
        uint16_t tbw, tbh;

        _display.drawLine(389, 430, 389 + 47 * passedHour, 430, GxEPD_BLACK);
        _display.drawLine(389 + 47 * passedHour + 329 / 7 * i, 430, 389 + 47 * passedHour + 329 / 7 * i, 433, GxEPD_BLACK);
        int hour = deviceInformation.timeManager.getHour();
        if (i > 0)
            hour = hour + (i >= 1 ? 1 : 0) + (i - 1) * 3;
        hour = hour >= 24 ? hour - 24 : hour;

        _display.getTextBounds(String(hour), 0, 0, &tbx, &tby, &tbw, &tbh);
        if (passedHour == .25 && i == 1)
            _display.setCursor(389 + (i == 0 ? 0 : 47 * passedHour) + 329 / 7 * (i - 1 < 0 ? 0 : i - 1) - tbw / 5, 436 + tbh);
        else
            _display.setCursor(389 + (i == 0 ? 0 : 47 * passedHour) + 329 / 7 * (i - 1 < 0 ? 0 : i - 1) - tbw / 2, 436 + tbh);
        _display.setCursor(389 + (i == 0 ? 0 : 47 * passedHour) + 329 / 7 * (i - 1 < 0 ? 0 : i - 1) - tbw / 2, 436 + tbh);
        _display.print(String(hour));
    }

    float lowerBorder = floor(minTemperature / 0.5f) * 0.5f;
    float upperBorder = ceil(maxTemperature / 0.5f) * 0.5f;
    if (upperBorder <= lowerBorder)
    {
        lowerBorder -= 0.25f;
        upperBorder += 0.25f;
    }
    float diagramStep = (upperBorder - lowerBorder) / 6.0;

    constexpr int16_t chartLeft = 389;
    constexpr int16_t chartRight = 765;
    constexpr int16_t chartWidth = chartRight - chartLeft;
    constexpr int sampleCount = 96;

    float temperatureX[sampleCount];
    float curveY[sampleCount];
    float smoothedCurveY[sampleCount];
    float splineSlopes[sampleCount];
    for (int i = 0; i < sampleCount; ++i)
        temperatureX[i] = chartLeft + static_cast<float>(i) * chartWidth / (sampleCount - 1);

    // Draw POP as a smoothed, dithered area instead of individual bars.
    for (int i = 0; i < sampleCount; ++i)
        curveY[i] = 430.0f - quarterHourlyForecast[i].pop * 200.0f;
    smoothSeriesForDisplay(curveY, smoothedCurveY, sampleCount);
    ConstrainedSpline::calculateSlopes(temperatureX, smoothedCurveY, sampleCount, splineSlopes);

    for (int16_t x = chartLeft; x < chartRight; ++x)
    {
        const int16_t popY = static_cast<int16_t>(ConstrainedSpline::interpolate(temperatureX, smoothedCurveY, splineSlopes, sampleCount, x) + 0.5f);
        _dithering.fillDitheredRect(x, popY, 1, 430 - popY, 5, GxEPD_BLACK);
    }

    const float temperatureRange = upperBorder - lowerBorder;
    for (int i = 0; i < sampleCount; ++i)
    {
        const float temperaturePosition = (quarterHourlyForecast[i].temp - lowerBorder) / temperatureRange;
        curveY[i] = 430.0f - temperaturePosition * 200.0f;
    }

    smoothSeriesForDisplay(curveY, smoothedCurveY, sampleCount);
    ConstrainedSpline::calculateSlopes(temperatureX, smoothedCurveY, sampleCount, splineSlopes);

    int16_t previousY = static_cast<int16_t>(ConstrainedSpline::interpolate(temperatureX, smoothedCurveY, splineSlopes, sampleCount, chartLeft) + 0.5f);
    for (int16_t x = chartLeft + 1; x <= chartRight; ++x)
    {
        const int16_t currentY = static_cast<int16_t>(ConstrainedSpline::interpolate(temperatureX, smoothedCurveY, splineSlopes, sampleCount, x) + 0.5f);
        _display.drawLine(x - 1, previousY - 1, x, currentY - 1, GxEPD_RED);
        _display.drawLine(x - 1, previousY, x, currentY, GxEPD_RED);
        _display.drawLine(x - 1, previousY + 1, x, currentY + 1, GxEPD_RED);
        previousY = currentY;
    }

    // Build horizontal grid lines and labels for the diagram
    for (int i = 0; i <= 5; i++)
    {
        const int16_t lineY = 430 - 40 * i;
        if (i > 0)
            _dithering.drawDitheredLine(387, lineY, 765, lineY, 10, GxEPD_BLACK);

        const String label = String(i * 20) + "%";
        _display.getTextBounds(label, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(DisplayConfig::Width - tbw - 2, lineY - tby - tbh / 2);
        _display.print(label);

        _display.getTextBounds(String(minTemperature + diagramStep * (i - 1), 1) + char(176), 770, 430 - 40 * i, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(378 - tbw, tby + tbh / 3 * 4);
        _display.print(String(minTemperature + diagramStep * (i - 1), 1) + char(176));
    }
}

void DisplayRenderer::drawFooter(const DeviceInformation &deviceInformation)
{
    int16_t tbx, tby;
    uint16_t tbw, tbh;

    _display.setFont(&Roboto_Regular_6pt8b);

    // Display current date and time in footer
    _display.getTextBounds(deviceInformation.time_string, 0, 0, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(795 - tbw, DisplayConfig::Height - tbh * 0.33);
    _display.print(deviceInformation.time_string);

    _display.fillRect(770 - tbw, 464, 16, 16, GxEPD_BLACK);
    _display.drawBitmap(770 - tbw, 464, DisplayAssets::wiTime16x16(), 16, 16, GxEPD_WHITE);

    // Display WiFi signal strength with appropriate icon
    _display.getTextBounds(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dbm)", 770 - tbw, DisplayConfig::Height, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(tbx - 10 - tbw, DisplayConfig::Height - tbh * 0.33);
    _display.print(String(deviceInformation.WiFi_Description) + " (" + deviceInformation.WiFi_Strength + " dBm)");
    _display.fillRect(tbx - 31 - tbw, 464, 16, 16, GxEPD_BLACK);

    if (deviceInformation.WiFi_Description == getStrings().excellent)
        _display.drawBitmap(tbx - 31 - tbw, 464, DisplayAssets::wifi16x16(), 16, 16, GxEPD_WHITE, GxEPD_BLACK);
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