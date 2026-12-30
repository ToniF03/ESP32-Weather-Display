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
Units Settings::_units = Units::Metric;
char Settings::Latitude[12] = "49.63278";
char Settings::Longitude[12] = "8.35916";

String Settings::LanguageCode() {
    switch (Settings::language) {
        case Language::English:
            return "en";
        case Language::German:
            return "de";
        case Language::Russian:
            return "ru";
        default:
            return "en"; // Default to English if the language is not recognized
    }
}

String Settings::Unit() {
    switch (Settings::_units) {
        case Units::Metric:
            return "metric";
        case Units::Imperial:
            return "imperial";
        default:
            return "metric"; // Default to Metric if the unit is not recognized
    }
}