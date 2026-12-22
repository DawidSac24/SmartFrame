#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C"
{
#endif

    esp_err_t ui_init(uint32_t stack_size, UBaseType_t priority);

    esp_err_t ui_next_view(void);

    esp_err_t ui_enable_view(const char *name);
    esp_err_t ui_disable_view(const char *name);

    esp_err_t ui_set_duration(const char *name,
                              uint32_t duration_ms);

    esp_err_t ui_set_theme(const char *name,
                           const char *theme);

    esp_err_t ui_set_priority(const char *name);
    esp_err_t ui_clear_priority(void);

#ifdef __cplusplus
}
#endif