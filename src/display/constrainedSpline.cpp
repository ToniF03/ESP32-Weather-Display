/*
 * Created at 2026-12-30
 * Author(s): Toni Fey
 * License: MIT
 * Description: Implementation of the ConstrainedSpline class for cubic spline interpolation with monotonicity constraints.
 */

#include "constrainedSpline.h"

namespace
{
float calculateEndpointSlope(const float firstWidth,
                              const float secondWidth,
                              const float firstSecant,
                              const float secondSecant)
{
    if (firstSecant == 0.0f || firstWidth <= 0.0f || secondWidth <= 0.0f)
        return 0.0f;

    float slope = ((2.0f * firstWidth + secondWidth) * firstSecant -
                   firstWidth * secondSecant) /
                  (firstWidth + secondWidth);
    if ((slope > 0.0f) != (firstSecant > 0.0f))
        return 0.0f;

    const float firstMagnitude = firstSecant < 0.0f ? -firstSecant : firstSecant;
    const float slopeMagnitude = slope < 0.0f ? -slope : slope;
    if ((firstSecant > 0.0f) != (secondSecant > 0.0f) && slopeMagnitude > 3.0f * firstMagnitude)
        slope = 3.0f * firstSecant;

    return slope;
}
}

void ConstrainedSpline::calculateSlopes(const float *xValues,
                                        const float *yValues,
                                        const int count,
                                        float *slopes)
{
    if (count <= 0)
        return;
    if (count == 1)
    {
        slopes[0] = 0.0f;
        return;
    }

    const float firstWidth = xValues[1] - xValues[0];
    if (firstWidth <= 0.0f)
        return;

    const float firstSecant = (yValues[1] - yValues[0]) / firstWidth;
    if (count == 2)
    {
        slopes[0] = firstSecant;
        slopes[1] = firstSecant;
        return;
    }

    const float secondWidth = xValues[2] - xValues[1];
    if (secondWidth <= 0.0f)
        return;
    const float secondSecant = (yValues[2] - yValues[1]) / secondWidth;
    slopes[0] = calculateEndpointSlope(firstWidth, secondWidth, firstSecant, secondSecant);

    for (int i = 1; i < count - 1; ++i)
    {
        const float previousWidth = xValues[i] - xValues[i - 1];
        const float nextWidth = xValues[i + 1] - xValues[i];
        if (previousWidth <= 0.0f || nextWidth <= 0.0f)
        {
            slopes[i] = 0.0f;
            continue;
        }

        const float previousSecant = (yValues[i] - yValues[i - 1]) / previousWidth;
        const float nextSecant = (yValues[i + 1] - yValues[i]) / nextWidth;
        if ((previousSecant > 0.0f && nextSecant > 0.0f) ||
            (previousSecant < 0.0f && nextSecant < 0.0f))
        {
            const float firstWeight = 2.0f * nextWidth + previousWidth;
            const float secondWeight = nextWidth + 2.0f * previousWidth;
            slopes[i] = (firstWeight + secondWeight) /
                        (firstWeight / previousSecant + secondWeight / nextSecant);
        }
        else
            slopes[i] = 0.0f;
    }

    const float lastWidth = xValues[count - 1] - xValues[count - 2];
    const float previousWidth = xValues[count - 2] - xValues[count - 3];
    if (lastWidth <= 0.0f || previousWidth <= 0.0f)
        return;

    const float lastSecant = (yValues[count - 1] - yValues[count - 2]) / lastWidth;
    const float previousSecant = (yValues[count - 2] - yValues[count - 3]) / previousWidth;
    slopes[count - 1] = calculateEndpointSlope(lastWidth, previousWidth, lastSecant, previousSecant);
}

float ConstrainedSpline::interpolate(const float *xValues,
                                     const float *yValues,
                                     const float *slopes,
                                     const int count,
                                     const float x)
{
    if (count <= 0)
        return 0.0f;
    if (x <= xValues[0] || count == 1)
        return yValues[0];
    if (x >= xValues[count - 1])
        return yValues[count - 1];

    int segment = 0;
    while (segment < count - 2 && x > xValues[segment + 1])
        ++segment;

    const float width = xValues[segment + 1] - xValues[segment];
    if (width <= 0.0f)
        return yValues[segment];

    const float t = (x - xValues[segment]) / width;
    const float tSquared = t * t;
    const float tCubed = tSquared * t;

    return (2.0f * tCubed - 3.0f * tSquared + 1.0f) * yValues[segment] +
           (tCubed - 2.0f * tSquared + t) * width * slopes[segment] +
           (-2.0f * tCubed + 3.0f * tSquared) * yValues[segment + 1] +
           (tCubed - tSquared) * width * slopes[segment + 1];
}
