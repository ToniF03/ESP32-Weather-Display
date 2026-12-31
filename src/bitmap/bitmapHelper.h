#pragma once

#include <pgmspace.h>
#include <Arduino.h>

struct Bounds
{
    int minX, minY, maxX, maxY;
    bool empty;
};

class BitmapHelper
{
public:
    BitmapHelper() = default;
    Bounds getBitmapBounds(const unsigned char *bitmap, int width, int height, bool activeLow = true);
};