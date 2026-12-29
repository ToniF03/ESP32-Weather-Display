#include "displayAssets.h"

#include <resources/fonts/Roboto_Regular/Roboto_Regular_11pt8b.h>
#include <resources/icons/16x16/wi_time_1_16x16.h>
#include <resources/icons/16x16/wifi_16x16.h>
#include <resources/icons/16x16/wifi_1_bar_16x16.h>
#include <resources/icons/16x16/wifi_2_bar_16x16.h>
#include <resources/icons/16x16/wifi_3_bar_16x16.h>
#include <resources/icons/196x196/wifi_x_196x196.h>
#include <resources/icons/196x196/wi_cloud_down_196x196.h>
#include <resources/icons/196x196/wi_time_4_196x196.h>

namespace DisplayAssets
{
    const GFXfont *robotoRegular11pt()
    {
        return &Roboto_Regular_11pt8b;
    }

    const uint8_t *wifiX196x196()
    {
        return wifi_x_196x196;
    }

    const uint8_t *wiCloudDown_196x196()
    {
        return wi_cloud_down_196x196;
    }

    const uint8_t *wiTime4196x196()
    {
        return wi_time_4_196x196;
    }

    const uint8_t *wiTime16x16()
    {
        return wi_time_1_16x16;
    }

    const uint8_t *time16x16()
    {
        return wi_time_1_16x16;
    }

    const uint8_t *wifi16x16()
    {
        return wifi_16x16;
    }

    const uint8_t *wifi3Bar16x16()
    {
        return wifi_3_bar_16x16;
    }

    const uint8_t *wifi2Bar16x16()
    {
        return wifi_2_bar_16x16;
    }

    const uint8_t *wifi1Bar16x16()
    {
        return wifi_1_bar_16x16;
    }
}
