#include "ui.h"
#include "ui.hpp"
#include "ui_internal.hpp"

namespace ui
{
    esp_err_t register_view(view &item,
                            std::uint32_t duration_ms)
    {
        if (!view_scheduler.register_view(item, duration_ms))
            return ESP_FAIL;

        return ESP_OK;
    }
}

extern "C" esp_err_t ui_next_view(void)
{
    ui::view_scheduler.next_view();

    return ESP_OK;
}

extern "C" esp_err_t ui_enable_view(const char *name)
{
    if (!name)
        return ESP_ERR_INVALID_ARG;

    if (!ui::view_scheduler.enable_view(name))
        return ESP_ERR_NOT_FOUND;

    return ESP_OK;
}