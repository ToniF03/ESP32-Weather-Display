/*
 * Created on: 2026-12-28
 * Author(s): Toni Fey
 * License: MIT
 * Description: Implementation of Settings storage and defaults. Defines and
 *              initializes the static Language setting used across the
 *              application.
 */

#include "settings.h"

Language Settings::language = Language::English;
Units Settings::units = Units::Metric;
char Settings::Latitude[12] = "49.63278";
char Settings::Longitude[12] = "8.35916";