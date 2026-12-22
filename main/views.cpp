#include "views.h"
#include "clock_view.hpp"
#include "ui.hpp"

namespace
{
    smartframe::clock_view clock_face;
}

esp_err_t app_register_views(void)
{
    const auto err = ui::register_view(clock_face, 5000);
    if (err != ESP_OK)
        return err;

    return ui_enable_view("clock");
}
