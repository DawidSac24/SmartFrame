#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "esp_err.h"
#include "ui_option.h"
#include "freertos/FreeRTOS.h"

#ifdef __cplusplus
extern "C"
{
#endif

#define UI_MAX_VIEWS 16
#define UI_MAX_THEMES 16
#define UI_MAX_OPTIONS 16

    // Snapshot strings point to static view metadata.
    struct ui_screen {
        const char *id;
        const char *theme;
        uint32_t duration_ms;
        int active; // -1 preserves the current setting on partial updates.
        size_t option_count;
        size_t theme_count;
        const char *themes[UI_MAX_THEMES];
    };

    struct ui_settings {
        int brightness;
        int orientation;
        int spotify_exclusive;
        size_t count;
        struct ui_screen screens[UI_MAX_VIEWS];
        // Packed in screen order to avoid reserving an array per view.
        struct ui_option options[UI_MAX_OPTIONS];
    };

    esp_err_t ui_snapshot(struct ui_settings *settings);
    esp_err_t ui_apply(const struct ui_settings *settings);

    esp_err_t ui_init(uint32_t stack_size, UBaseType_t priority);

    esp_err_t ui_next_view(void);

    esp_err_t ui_enable_view(const char *name);
    esp_err_t ui_disable_view(const char *name);

    esp_err_t ui_set_duration(const char *name,
                              uint32_t duration_ms);

    esp_err_t ui_set_theme(const char *name,
                           const char *theme);

    esp_err_t ui_set_option(const char *name, const char *key, int32_t value);

    esp_err_t ui_set_priority(const char *name);
    esp_err_t ui_clear_priority(void);

#ifdef __cplusplus
}
#endif