#include "views.h"
#include "clock_view.hpp"
#include "custom_image_view.hpp"
#include "spotify_view.hpp"
#include "weather_view.hpp"
#include "ui.hpp"
#include "esp_check.h"

namespace {
ui::panel_cache images;
smartframe::clock::view clock_face;
smartframe::weather_view weather{images};
smartframe::spotify_view spotify{images};
smartframe::custom_image_view custom_image{images};
}

esp_err_t app_register_views(void)
{
    ESP_RETURN_ON_ERROR(ui::register_view(clock_face, 5000), "views", "clock");
    ESP_RETURN_ON_ERROR(ui::register_view(weather, 5000), "views", "weather");
    ESP_RETURN_ON_ERROR(ui::register_view(spotify, 15000), "views", "spotify");
    ESP_RETURN_ON_ERROR(ui::register_view(custom_image, 5000), "views", "custom image");
    ESP_RETURN_ON_ERROR(ui_enable_view("clock"), "views", "enable clock");
    ESP_RETURN_ON_ERROR(ui_enable_view("weather"), "views", "enable weather");
    ESP_RETURN_ON_ERROR(ui_enable_view("spotify"), "views", "enable spotify");
    return ui_set_priority("spotify");
}
