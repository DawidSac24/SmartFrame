#include "ui.h"
#include "ui_internal.hpp"
#include "gfx.h"
#include "esp_timer.h"
#include "freertos/task.h"

static void ui_task(void *)
{
    auto previous_ms = esp_timer_get_time() / 1000;
    for (;;)
    {
        const auto now_ms = esp_timer_get_time() / 1000;
        const auto elapsed_ms = static_cast<std::uint32_t>(now_ms - previous_ms);
        previous_ms = now_ms;

        ui::process_controls();
        ui::view_scheduler.update(elapsed_ms);
        gfx_clear();
        ui::view_scheduler.draw(elapsed_ms);
        gfx_update();

        vTaskDelay(pdMS_TO_TICKS(33) ? pdMS_TO_TICKS(33) : 1);
    }
}

esp_err_t ui_init(uint32_t stack_size, UBaseType_t priority)
{
    const auto err = gfx_init();
    if (err != ESP_OK)
        return err;

    if (ui::start_controls() != ESP_OK)
        return ESP_ERR_NO_MEM;

    if (xTaskCreatePinnedToCore(ui_task, "ui_task", stack_size, nullptr,
                                priority, nullptr, 1) != pdPASS)
        return ESP_FAIL;

    return ESP_OK;
}
