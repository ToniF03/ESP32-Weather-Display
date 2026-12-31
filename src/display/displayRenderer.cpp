/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Rendering logic for the ESP32 Weather Display project
 */
#include "displayRenderer.h"
#include "displayAssets.h"
#include "constrainedSpline.h"

/**
 * @brief A namespace for the display renderer.
 */
namespace
{
    /**
     * @brief Smooths a series of values for display purposes.
     * @param values The input values to be smoothed.
     * @param smoothedValues The output smoothed values.
     * @param count The number of values in the arrays.
     */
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
/**
 * Constructor for the DisplayRenderer class.
 */
DisplayRenderer::DisplayRenderer()
    : _display(DisplayConfig::DisplayModel(Pins::CS, Pins::DC, Pins::RST, Pins::BSY)),
      _dithering(_display)
{
}

/**
 * Initializes the display with the specified rotation and text color.
 * @param rotation The rotation of the display.
 * @param textColor The color of the text.
 */
void DisplayRenderer::init(const int rotation,
                           const uint16_t textColor)
{
    _display.init();
    _display.setRotation(rotation);
    _display.setTextColor(textColor);
    _display.firstPage();
    Serial.println("[✓] Display initialized successfully");
}

/**
 * Draws a demo pattern on the display, consisting of three vertical stripes in white, red, and black colors.
 * The demo pattern is drawn using the display's firstPage() and nextPage() methods to handle the display's page-based rendering.
 */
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

/**
 * Splits the given text into two parts at approximately two-thirds of the spaces in the text.
 * The first part will contain the first two-thirds of the spaces, and the second part will contain the remaining one-third of the spaces.
 * If there are no spaces in the text, the entire text will be assigned to the first part, and the second part will be empty.
 * @param text The input text to be split.
 * @param firstPart The first part of the split text.
 * @param secondPart The second part of the split text.
 */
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

/**
 * Draws the "Connection Error" message on the display.
 * The message is split into two parts and centered on the screen.
 */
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

/**
 * Draws the "Fetching Error" message on the display.
 * The message is split into two parts and centered on the screen.
 */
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

/**
 * Draws the "Low Battery" warning message on the display.
 * The message is split into two parts and centered on the screen.
 */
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

/**
 * Draws the "Failed to fetch time" error message on the display.
 * The message is split into two parts and centered on the screen.
 */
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

/**
 * Draws the main dashboard on the display, including the temperature and precipitation diagram.
 * The dashboard is drawn in pages to accommodate the display's memory limitations.
 * @param dailyForecast Pointer to an array of DailyForecast structures containing the daily forecast data.
 * @param currentForecast Pointer to an array of CurrentForecast structures containing the current forecast data.
 * @param quarterHourlyForecast Pointer to an array of QuarterHourForecast structures containing the quarter-hourly forecast data.
 * @param deviceInformation Reference to a DeviceInformation structure containing device information.
 */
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
        drawDailyForecast(dailyForecast, deviceInformation);
        drawCurrentWeather(currentForecast, deviceInformation);
        drawDiagram(quarterHourlyForecast, minTemperature, maxTemperature, deviceInformation);
        drawFooter(deviceInformation);
    } while (_display.nextPage());
}

/**
 * Draws the temperature and precipitation diagram based on quarter-hourly forecast data.
 * The diagram includes vertical grid lines, temperature curves, and precipitation areas.
 * @param quarterHourlyForecast Pointer to an array of QuarterHourForecast structures containing the forecast data.
 * @param minTemperature The minimum temperature value for scaling the diagram.
 * @param maxTemperature The maximum temperature value for scaling the diagram.
 * @param deviceInformation Reference to a DeviceInformation structure containing device information.
 */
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

/**
 * Draws the daily forecast section of the display, which includes weather icons, temperature ranges, and weekday labels for the next four days.
 * The daily forecast is drawn in a horizontal layout, with each day's forecast represented by an icon and corresponding temperature range.
 * @param dailyForecast Pointer to an array of DailyForecast structures containing the daily forecast data for the next four days.
 * @param deviceInformation Reference to a DeviceInformation structure containing device information, including the current weekday
 */
void DisplayRenderer::drawDailyForecast(DailyForecast *dailyForecast, DeviceInformation &deviceInformation)
{
    int16_t tbx, tby;
    uint16_t tbw, tbh;

    _display.setFont(&Roboto_Regular_6pt8b);
    for (int i = 0; i < 4; i++)
    {
        _display.fillRect(688 - 112 * i, 32, 96, 96, GxEPD_BLACK);
        _display.drawBitmap(688 - 112 * i, 32, getForecastBitmap96(dailyForecast[i].weatherConditionId, dailyForecast[i].cloudCoverage, dailyForecast[i].windSpeed), 96, 96, GxEPD_WHITE);
        _display.setFont(&Roboto_Regular_8pt8b);
        _display.getTextBounds(String(dailyForecast[i].temperatureMax, 0) + char(176) + "|" + String(dailyForecast[i].temperatureMin, 0) + char(176), 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(736 - 112 * i - (tbw / 2), 130 + tbh);
        _display.print(String(dailyForecast[i].temperatureMax, 0) + char(176) + "|" + String(dailyForecast[i].temperatureMin, 0) + char(176));

        String weekday;
        int weekday_int = (deviceInformation.weekday + 3 - i) % 7;

        weekday = getWeekday(weekday_int);
        weekday = weekday.substring(0, 3);

        _display.getTextBounds(weekday, 0, 0, &tbx, &tby, &tbw, &tbh);
        _display.setCursor(736 - 112 * i - (tbw / 2), 56 - tbh * 1.5);
        _display.print(weekday);
    }
}

/**
 * Draws the current weather section of the display, which includes the current temperature, weather icon, and additional weather information.
 * The current weather section is drawn in the upper-left corner of the display and is updated with the latest weather data.
 * @param currentForecast Pointer to a CurrentForecast structure containing the current weather data, including temperature
 * @param deviceInformation Reference to a DeviceInformation structure containing device information, including the current date and time, WiFi signal strength, and description.
 */
void DisplayRenderer::drawCurrentWeather(CurrentForecast *currentForecast, DeviceInformation &deviceInformation)
{
    int16_t tbx, tby;
    uint16_t tbw, tbh;

    // Draw current weather icon
    _display.fillRect(5, 5, 196, 196, GxEPD_BLACK);
    _display.drawBitmap(5, 5, getForecastBitmap196(currentForecast->weatherConditionId, currentForecast->clouds, currentForecast->wind_speed), 196, 196, GxEPD_WHITE);

    // Draw current temperature and feels-like text to the right of the weather icon
    constexpr int16_t temperatureLeft = 196;
    constexpr int16_t temperatureTop = 40;

    _display.setFont(&Roboto_Regular_48pt8b_temperature);

    String tempString = String(currentForecast->temp, 0);
    tempString.trim();
    _display.getTextBounds(tempString, 196, 0, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(temperatureLeft - (tbx - temperatureLeft), temperatureTop - tby);
    _display.print(tempString);

    uint16_t nl = temperatureLeft + tbw, ntb = temperatureTop + tbh;
    _display.setFont(&Roboto_Regular_20pt8b);
    String unitSign;
    if (deviceInformation.settings->Unit() == "metric")
        unitSign = "C";
    else if (deviceInformation.settings->Unit() == "imperial")
        unitSign = "F";
    tempString = String(char(176)) + unitSign;
    _display.getTextBounds(tempString, 0, 0, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(nl - tbx + 5, temperatureTop - tby);
    _display.print(tempString);

    _display.setFont(&Roboto_Regular_10pt8b);
    String feelsLikeString = "Feels like " + String(currentForecast->feelsLike, 0) + char(176) + unitSign;
    _display.getTextBounds(feelsLikeString, 0, 0, &tbx, &tby, &tbw, &tbh);
    _display.setCursor(temperatureLeft - tbx, ntb - tby + 5);
    _display.print(feelsLikeString);
}

/**
 * Draws the footer section of the display, which includes the current date and time, as well as the WiFi signal strength and description.
 * The footer is drawn at the bottom of the display and is updated with the latest device information.
 * @param deviceInformation Reference to a DeviceInformation structure containing device information, including the current date and time, WiFi signal strength, and description.
 */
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

/**
 * Fills a polygon defined by four vertices with the specified color.
 * The polygon is filled by dividing it into two triangles and filling each triangle separately.
 * @param x1 The x-coordinate of the first vertex.
 * @param y1 The y-coordinate of the first vertex.
 * @param x2 The x-coordinate of the second vertex.
 * @param y2 The y-coordinate of the second vertex.
 * @param x3 The x-coordinate of the third vertex.
 * @param y3 The y-coordinate of the third vertex.
 * @param x4 The x-coordinate of the fourth vertex.
 * @param y4 The y-coordinate of the fourth vertex.
 * @param color The color to fill the polygon with.
 */
void DisplayRenderer::fillPolygon(int16_t x1, int16_t y1, int16_t x2, int16_t y2, int16_t x3, int16_t y3, int16_t x4, int16_t y4, uint16_t color)
{
    _display.fillTriangle(x1, y1, x2, y2, x3, y3, color);
    _display.fillTriangle(x2, y2, x3, y3, x4, y4, color);
}

/**
 * Puts the display into hibernation mode.
 */
void DisplayRenderer::hibernate()
{
    _display.hibernate();
}

/**
 * Returns the appropriate weather icon bitmap based on the provided weather condition ID, cloud coverage, wind speed, and wind gust.
 * The function selects the icon based on the weather condition ID and additional parameters to determine if it's cloudy or windy.
 * @param id The weather condition ID (e.g., 200 for Thunderstorm, 500 for Rain, etc.).
 * @param clouds The cloud coverage percentage (0-100).
 * @param wind_speed The wind speed in m/s.
 * @return A pointer to the appropriate weather icon bitmap.
 */
const uint8_t *DisplayRenderer::getForecastBitmap96(int id, float clouds, float wind_speed)
{
    // always using the day icon for weather forecast
    // bool day = current.weather.icon.endsWith("d");
    bool cloudy = clouds > 60.25;      // partly cloudy / partly sunny
    bool windy = (wind_speed >= 32.2); // m/s

    switch (id)
    {
    // Group 2xx: Thunderstorm
    case 200: // Thunderstorm  thunderstorm with light rain     11d
    case 201: // Thunderstorm  thunderstorm with rain           11d
    case 202: // Thunderstorm  thunderstorm with heavy rain     11d
    case 210: // Thunderstorm  light thunderstorm               11d
    case 211: // Thunderstorm  thunderstorm                     11d
    case 212: // Thunderstorm  heavy thunderstorm               11d
    case 221: // Thunderstorm  ragged thunderstorm              11d
        if (!cloudy)
        {
            return wi_day_thunderstorm_96x96;
        }
        return wi_thunderstorm_96x96;
    case 230: // Thunderstorm  thunderstorm with light drizzle  11d
    case 231: // Thunderstorm  thunderstorm with drizzle        11d
    case 232: // Thunderstorm  thunderstorm with heavy drizzle  11d
        if (!cloudy)
        {
            return wi_day_storm_showers_96x96;
        }
        return wi_storm_showers_96x96;
    // Group 3xx: Drizzle
    case 300: // Drizzle       light intensity drizzle          09d
    case 301: // Drizzle       drizzle                          09d
    case 302: // Drizzle       heavy intensity drizzle          09d
    case 310: // Drizzle       light intensity drizzle rain     09d
    case 311: // Drizzle       drizzle rain                     09d
    case 312: // Drizzle       heavy intensity drizzle rain     09d
    case 313: // Drizzle       shower rain and drizzle          09d
    case 314: // Drizzle       heavy shower rain and drizzle    09d
    case 321: // Drizzle       shower drizzle                   09d
        if (!cloudy)
        {
            return wi_day_showers_96x96;
        }
        return wi_showers_96x96;
    // Group 5xx: Rain
    case 500: // Rain          light rain                       10d
    case 501: // Rain          moderate rain                    10d
    case 502: // Rain          heavy intensity rain             10d
    case 503: // Rain          very heavy rain                  10d
    case 504: // Rain          extreme rain                     10d
        if (!cloudy && windy)
        {
            return wi_day_rain_wind_96x96;
        }
        if (!cloudy)
        {
            return wi_day_rain_96x96;
        }
        if (windy)
        {
            return wi_rain_wind_96x96;
        }
        return wi_rain_96x96;
    case 511: // Rain          freezing rain                    13d
        if (!cloudy)
        {
            return wi_day_rain_mix_96x96;
        }
        return wi_rain_mix_96x96;
    case 520: // Rain          light intensity shower rain      09d
    case 521: // Rain          shower rain                      09d
    case 522: // Rain          heavy intensity shower rain      09d
    case 531: // Rain          ragged shower rain               09d
        if (!cloudy)
        {
            return wi_day_showers_96x96;
        }
        return wi_showers_96x96;
    // Group 6xx: Snow
    case 600: // Snow          light snow                       13d
    case 601: // Snow          Snow                             13d
    case 602: // Snow          Heavy snow                       13d
        if (!cloudy && windy)
        {
            return wi_day_snow_wind_96x96;
        }
        if (!cloudy)
        {
            return wi_day_snow_96x96;
        }
        if (windy)
        {
            return wi_snow_wind_96x96;
        }
        return wi_snow_96x96;
    case 611: // Snow          Sleet                            13d
    case 612: // Snow          Light shower sleet               13d
    case 613: // Snow          Shower sleet                     13d
        if (!cloudy)
        {
            return wi_day_sleet_96x96;
        }
        return wi_sleet_96x96;
    case 615: // Snow          Light rain and snow              13d
    case 616: // Snow          Rain and snow                    13d
    case 620: // Snow          Light shower snow                13d
    case 621: // Snow          Shower snow                      13d
    case 622: // Snow          Heavy shower snow                13d
        if (!cloudy)
        {
            return wi_day_rain_mix_96x96;
        }
        return wi_rain_mix_96x96;
    // Group 7xx: Atmosphere
    case 701: // Mist          mist                             50d
        if (!cloudy)
        {
            return wi_day_fog_96x96;
        }
        return wi_fog_96x96;
    case 711: // Smoke         Smoke                            50d
        return wi_smoke_96x96;
    case 721: // Haze          Haze                             50d
        return wi_day_haze_96x96;
        if (!cloudy)
        {
            return wi_day_haze_96x96;
        }
        return wi_dust_96x96;
    case 731: // Dust          sand/dust whirls                 50d
        return wi_sandstorm_96x96;
    case 741: // Fog           fog                              50d
        if (!cloudy)
        {
            return wi_day_fog_96x96;
        }
        return wi_fog_96x96;
    case 751: // Sand          sand                             50d
        return wi_sandstorm_96x96;
    case 761: // Dust          dust                             50d
        return wi_dust_96x96;
    case 762: // Ash           volcanic ash                     50d
        return wi_volcano_96x96;
    case 771: // Squall        squalls                          50d
        return wi_cloudy_gusts_96x96;
    case 781: // Tornado       tornado                          50d
        return wi_tornado_96x96;
    // Group 800: Clear
    case 800: // Clear         clear sky                        01d 01n
        if (windy)
        {
            return wi_strong_wind_96x96;
        }
        return wi_day_sunny_96x96;
    // Group 80x: Clouds
    case 801: // Clouds        few clouds: 11-25%               02d 02n
        if (windy)
        {
            return wi_day_cloudy_gusts_96x96;
        }
        return wi_day_sunny_overcast_96x96;
    case 802: // Clouds        scattered clouds: 25-50%         03d 03n
    case 803: // Clouds        broken clouds: 51-84%            04d 04n
        if (windy)
        {
            return wi_day_cloudy_gusts_96x96;
        }
        return wi_day_cloudy_96x96;
    case 804: // Clouds        overcast clouds: 85-100%         04d 04n
        if (windy)
        {
            return wi_cloudy_gusts_96x96;
        }
        return wi_cloudy_96x96;
    default:
        // OpenWeatherMap maybe this is a new icon in one of the existing groups
        if (id >= 200 && id < 300)
        {
            return wi_thunderstorm_96x96;
        }
        if (id >= 300 && id < 400)
        {
            return wi_showers_96x96;
        }
        if (id >= 500 && id < 600)
        {
            return wi_rain_96x96;
        }
        if (id >= 600 && id < 700)
        {
            return wi_snow_96x96;
        }
        if (id >= 700 && id < 800)
        {
            return wi_fog_96x96;
        }
        if (id >= 800 && id < 900)
        {
            return wi_cloudy_96x96;
        }
        return wi_na_96x96;
    }
}

/**
 * Returns the appropriate weather icon bitmap based on the provided weather condition ID, cloud coverage, and wind speed.
 * The function selects the icon based on the weather condition ID and additional parameters to determine if it's cloudy or windy.
 * @param id The weather condition ID (e.g., 200 for Thunderstorm, 500 for Rain, etc.).
 * @param clouds The cloud coverage percentage (0-100).
 * @param wind_speed The wind speed in m/s.
 * @return A pointer to the appropriate weather icon bitmap.
 */
const uint8_t *DisplayRenderer::getForecastBitmap196(int id, float clouds, float wind_speed)
{
    // always using the day icon for weather forecast
    // bool day = current.weather.icon.endsWith("d");
    bool cloudy = clouds > 60.25;      // partly cloudy / partly sunny
    bool windy = (wind_speed >= 32.2); // m/s

    switch (id)
    {
    // Group 2xx: Thunderstorm
    case 200: // Thunderstorm  thunderstorm with light rain     11d
    case 201: // Thunderstorm  thunderstorm with rain           11d
    case 202: // Thunderstorm  thunderstorm with heavy rain     11d
    case 210: // Thunderstorm  light thunderstorm               11d
    case 211: // Thunderstorm  thunderstorm                     11d
    case 212: // Thunderstorm  heavy thunderstorm               11d
    case 221: // Thunderstorm  ragged thunderstorm              11d
        if (!cloudy)
        {
            return wi_day_thunderstorm_196x196;
        }
        return wi_thunderstorm_196x196;
    case 230: // Thunderstorm  thunderstorm with light drizzle  11d
    case 231: // Thunderstorm  thunderstorm with drizzle        11d
    case 232: // Thunderstorm  thunderstorm with heavy drizzle  11d
        if (!cloudy)
        {
            return wi_day_storm_showers_196x196;
        }
        return wi_storm_showers_196x196;
    // Group 3xx: Drizzle
    case 300: // Drizzle       light intensity drizzle          09d
    case 301: // Drizzle       drizzle                          09d
    case 302: // Drizzle       heavy intensity drizzle          09d
    case 310: // Drizzle       light intensity drizzle rain     09d
    case 311: // Drizzle       drizzle rain                     09d
    case 312: // Drizzle       heavy intensity drizzle rain     09d
    case 313: // Drizzle       shower rain and drizzle          09d
    case 314: // Drizzle       heavy shower rain and drizzle    09d
    case 321: // Drizzle       shower drizzle                   09d
        if (!cloudy)
        {
            return wi_day_showers_196x196;
        }
        return wi_showers_196x196;
    // Group 5xx: Rain
    case 500: // Rain          light rain                       10d
    case 501: // Rain          moderate rain                    10d
    case 502: // Rain          heavy intensity rain             10d
    case 503: // Rain          very heavy rain                  10d
    case 504: // Rain          extreme rain                     10d
        if (!cloudy && windy)
        {
            return wi_day_rain_wind_196x196;
        }
        if (!cloudy)
        {
            return wi_day_rain_196x196;
        }
        if (windy)
        {
            return wi_rain_wind_196x196;
        }
        return wi_rain_196x196;
    case 511: // Rain          freezing rain                    13d
        if (!cloudy)
        {
            return wi_day_rain_mix_196x196;
        }
        return wi_rain_mix_196x196;
    case 520: // Rain          light intensity shower rain      09d
    case 521: // Rain          shower rain                      09d
    case 522: // Rain          heavy intensity shower rain      09d
    case 531: // Rain          ragged shower rain               09d
        if (!cloudy)
        {
            return wi_day_showers_196x196;
        }
        return wi_showers_196x196;
    // Group 6xx: Snow
    case 600: // Snow          light snow                       13d
    case 601: // Snow          Snow                             13d
    case 602: // Snow          Heavy snow                       13d
        if (!cloudy && windy)
        {
            return wi_day_snow_wind_196x196;
        }
        if (!cloudy)
        {
            return wi_day_snow_196x196;
        }
        if (windy)
        {
            return wi_snow_wind_196x196;
        }
        return wi_snow_196x196;
    case 611: // Snow          Sleet                            13d
    case 612: // Snow          Light shower sleet               13d
    case 613: // Snow          Shower sleet                     13d
        if (!cloudy)
        {
            return wi_day_sleet_196x196;
        }
        return wi_sleet_196x196;
    case 615: // Snow          Light rain and snow              13d
    case 616: // Snow          Rain and snow                    13d
    case 620: // Snow          Light shower snow                13d
    case 621: // Snow          Shower snow                      13d
    case 622: // Snow          Heavy shower snow                13d
        if (!cloudy)
        {
            return wi_day_rain_mix_196x196;
        }
        return wi_rain_mix_196x196;
    // Group 7xx: Atmosphere
    case 701: // Mist          mist                             50d
        if (!cloudy)
        {
            return wi_day_fog_196x196;
        }
        return wi_fog_196x196;
    case 711: // Smoke         Smoke                            50d
        return wi_smoke_196x196;
    case 721: // Haze          Haze                             50d
        return wi_day_haze_196x196;
        if (!cloudy)
        {
            return wi_day_haze_196x196;
        }
        return wi_dust_196x196;
    case 731: // Dust          sand/dust whirls                 50d
        return wi_sandstorm_196x196;
    case 741: // Fog           fog                              50d
        if (!cloudy)
        {
            return wi_day_fog_196x196;
        }
        return wi_fog_196x196;
    case 751: // Sand          sand                             50d
        return wi_sandstorm_196x196;
    case 761: // Dust          dust                             50d
        return wi_dust_196x196;
    case 762: // Ash           volcanic ash                     50d
        return wi_volcano_196x196;
    case 771: // Squall        squalls                          50d
        return wi_cloudy_gusts_196x196;
    case 781: // Tornado       tornado                          50d
        return wi_tornado_196x196;
    // Group 800: Clear
    case 800: // Clear         clear sky                        01d 01n
        if (windy)
        {
            return wi_strong_wind_196x196;
        }
        return wi_day_sunny_196x196;
    // Group 80x: Clouds
    case 801: // Clouds        few clouds: 11-25%               02d 02n
        if (windy)
        {
            return wi_day_cloudy_gusts_196x196;
        }
        return wi_day_sunny_overcast_196x196;
    case 802: // Clouds        scattered clouds: 25-50%         03d 03n
    case 803: // Clouds        broken clouds: 51-84%            04d 04n
        if (windy)
        {
            return wi_day_cloudy_gusts_196x196;
        }
        return wi_day_cloudy_196x196;
    case 804: // Clouds        overcast clouds: 85-100%         04d 04n
        if (windy)
        {
            return wi_cloudy_gusts_196x196;
        }
        return wi_cloudy_196x196;
    default:
        // OpenWeatherMap maybe this is a new icon in one of the existing groups
        if (id >= 200 && id < 300)
        {
            return wi_thunderstorm_196x196;
        }
        if (id >= 300 && id < 400)
        {
            return wi_showers_196x196;
        }
        if (id >= 500 && id < 600)
        {
            return wi_rain_196x196;
        }
        if (id >= 600 && id < 700)
        {
            return wi_snow_196x196;
        }
        if (id >= 700 && id < 800)
        {
            return wi_fog_196x196;
        }
        if (id >= 800 && id < 900)
        {
            return wi_cloudy_196x196;
        }
        return wi_na_196x196;
    }
}

/**
 * Returns the appropriate battery icon bitmap based on the provided battery percentage.
 * The function selects the icon based on the battery percentage, with different icons for various battery levels
 * @param batPercent The battery percentage (0-100)
 * @return A pointer to the appropriate battery icon bitmap
 */
const uint8_t *DisplayRenderer::getBatBitmap16(uint32_t batPercent)
{
    if (batPercent >= 93)
    {
        return battery_full_90deg_16x16;
    }
    else if (batPercent >= 79)
    {
        return battery_6_bar_90deg_16x16;
    }
    else if (batPercent >= 65)
    {
        return battery_5_bar_90deg_16x16;
    }
    else if (batPercent >= 50)
    {
        return battery_4_bar_90deg_16x16;
    }
    else if (batPercent >= 36)
    {
        return battery_3_bar_90deg_16x16;
    }
    else if (batPercent >= 22)
    {
        return battery_2_bar_90deg_16x16;
    }
    else if (batPercent >= 8)
    {
        return battery_1_bar_90deg_16x16;
    }
    else
    { // batPercent < 8
        return battery_0_bar_90deg_16x16;
    }
}