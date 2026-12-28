/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Dithering and grayscale rendering utilities for drawing
 *              pixels and geometric shapes on the target display.
 */

#pragma once

#include <Arduino.h>

#include "dithering.h"
#include "config/displayConfig.h"

class Dithering
{
public:
    explicit Dithering(DisplayConfig::DisplayType &display);

    void drawDitheredPixel(int x, int y, uint8_t level, uint16_t color);

    /**
     * Draw a rectangle outline with dithered grayscale
     * @param x Top-left X coordinate
     * @param y Top-left Y coordinate
     * @param w Width
     * @param h Height
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void drawDitheredRect(int x, int y, int w, int h, uint8_t level, uint16_t color);

    /**
     * Fill a rectangle with dithered grayscale
     * @param x Top-left X coordinate
     * @param y Top-left Y coordinate
     * @param w Width
     * @param h Height
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void fillDitheredRect(int x, int y, int w, int h, uint8_t level, uint16_t color);

    /**
     * Draw a circle outline with dithered grayscale
     * @param xc Center X coordinate
     * @param yc Center Y coordinate
     * @param r Radius
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void drawDitheredCircle(int x, int y, int radius, uint8_t level, uint16_t color);

    /**
     * Fill a circle with dithered grayscale
     * @param xc Center X coordinate
     * @param yc Center Y coordinate
     * @param r Radius
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void fillDitheredCircle(int x, int y, int radius, uint8_t level, uint16_t color);

    /**
     * Draw a rounded rectangle outline with dithered grayscale
     * @param x Top-left X coordinate
     * @param y Top-left Y coordinate
     * @param w Width
     * @param h Height
     * @param radius Corner radius
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void drawDitheredRoundRect(int x, int y, int w, int h, int radius, uint8_t level, uint16_t color);

    /**
     * Fill a rounded rectangle with dithered grayscale
     * @param x Top-left X coordinate
     * @param y Top-left Y coordinate
     * @param w Width
     * @param h Height
     * @param radius Corner radius
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void fillDitheredRoundRect(int x, int y, int w, int h, int radius, uint8_t level, uint16_t color);

    /**
     * Draw a line with dithered grayscale
     * @param x0 Start X coordinate
     * @param y0 Start Y coordinate
     * @param x1 End X coordinate
     * @param y1 End Y coordinate
     * @param level Grayscale level (0-17)
     * @param color Color to use for the dithered pixels
     */
    void drawDitheredLine(int x0, int y0, int x1, int y1, uint8_t level, uint16_t color);

private:
    DisplayConfig::DisplayType &display;

    bool isPixelBlack(uint16_t x, uint16_t y, uint8_t level);

    const uint8_t Bayer4x4[4][4] =
        {
            {0, 8, 2, 10},
            {12, 4, 14, 6},
            {3, 11, 1, 9},
            {15, 7, 13, 5}};
};