/*
 * Created at 2026-12-30
 * Author(s): Toni Fey
 * License: MIT
 * Description: Implementation of the ConstrainedSpline class for cubic spline interpolation with monotonicity constraints.
 */

#pragma once

namespace ConstrainedSpline
{
void calculateSlopes(const float *xValues, const float *yValues, int count, float *slopes);
float interpolate(const float *xValues, const float *yValues, const float *slopes, int count, float x);
}
