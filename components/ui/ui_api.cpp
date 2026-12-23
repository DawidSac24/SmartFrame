#include "ui.hpp"
#include "ui_internal.hpp"
#include "gfx.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"

namespace
{
using ui::view_scheduler;

// The submitting task waits until the UI task finishes using its arguments.
struct request {
    esp_err_t (*execute)(void *);
    void *context;
    SemaphoreHandle_t done;
    esp_err_t result;
};

QueueHandle_t requests;

template <class Action> esp_err_t submit(Action action)
{
    if (!requests)
        return action(); // Single-threaded registration before ui_init.

    StaticSemaphore_t storage;
    request call{[](void *ctx) -> esp_err_t { return (*static_cast<Action *>(ctx))(); }, &action,
                 xSemaphoreCreateBinaryStatic(&storage), ESP_FAIL};
    request *ptr = &call;
    if (xQueueSend(requests, &ptr, pdMS_TO_TICKS(100)) != pdTRUE)
        return ESP_ERR_TIMEOUT;
    xSemaphoreTake(call.done, portMAX_DELAY);
    return call.result;
}

esp_err_t apply(const ui_settings &settings)
{
    if (settings.count > view_scheduler.size() || settings.brightness < -1 ||
        settings.brightness > 255 || settings.orientation < -1 || settings.orientation > 3 ||
        settings.spotify_exclusive < -1 || settings.spotify_exclusive > 1)
        return ESP_ERR_INVALID_ARG;

    // Validate the entire batch before touching the live rotation.
    size_t offset = 0;
    bool reorder = settings.count == view_scheduler.size();
    for (size_t i = 0; i < settings.count; ++i) {
        const auto &s = settings.screens[i];
        if (!s.id || s.active < -1 || s.active > 1)
            return ESP_ERR_INVALID_ARG;
        auto *slot = view_scheduler.lookup(s.id);
        if (!slot)
            return ESP_ERR_NOT_FOUND;
        if (s.option_count > UI_MAX_OPTIONS - offset)
            return ESP_ERR_INVALID_ARG;
        if (s.option_count && !slot->item->configure({settings.options + offset, s.option_count}, false))
            return ESP_ERR_INVALID_ARG;
        offset += s.option_count;
        auto choices = slot->item->themes();
        if (s.theme && std::find(choices.begin(), choices.end(), s.theme) == choices.end())
            return ESP_ERR_INVALID_ARG;
        for (size_t j = 0; j < i; ++j)
            if (std::string_view(settings.screens[j].id) == s.id)
                return ESP_ERR_INVALID_ARG;
        reorder &= s.active != -1;
    }

    offset = 0;
    if (reorder)
        for (size_t i = 0; i < settings.count; ++i)
            view_scheduler.disable_view(settings.screens[i].id);

    for (size_t i = 0; i < settings.count; ++i) {
        const auto &s = settings.screens[i];
        auto *slot = view_scheduler.lookup(s.id);
        if (s.option_count) {
            slot->item->configure({settings.options + offset, s.option_count}, true);
            offset += s.option_count;
        }
        if (s.duration_ms)
            slot->duration_ms = s.duration_ms;
        if (s.theme)
            slot->item->set_theme(s.theme);
        if (s.active == 1)
            view_scheduler.enable_view(s.id);
        else if (s.active == 0)
            view_scheduler.disable_view(s.id);
    }
    if (settings.brightness >= 0)
        gfx_set_brightness(settings.brightness);
    if (settings.orientation >= 0)
        gfx_set_rotation(settings.orientation);
    if (settings.spotify_exclusive == 1)
        view_scheduler.set_priority("spotify");
    else if (settings.spotify_exclusive == 0)
        view_scheduler.clear_priority();
    return ESP_OK;
}
} // namespace

namespace ui
{
esp_err_t start_controls()
{
    requests = xQueueCreate(4, sizeof(request *));
    return requests ? ESP_OK : ESP_ERR_NO_MEM;
}

void process_controls()
{
    request *call;
    while (xQueueReceive(requests, &call, 0) == pdTRUE) {
        call->result = call->execute(call->context);
        xSemaphoreGive(call->done);
    }
}

esp_err_t register_view(view &item, std::uint32_t duration_ms)
{
    if (requests || item.themes().size() > UI_MAX_THEMES)
        return ESP_ERR_INVALID_STATE;
    return view_scheduler.register_view(item, duration_ms) ? ESP_OK : ESP_FAIL;
}
} // namespace ui

esp_err_t ui_snapshot(ui_settings *out)
{
    if (!out)
        return ESP_ERR_INVALID_ARG;
    return submit([=] {
        out->brightness = gfx_get_brightness();
        out->orientation = gfx_get_rotation();
        auto *preferred = view_scheduler.preferred();
        out->spotify_exclusive = preferred && preferred->name() == "spotify";
        size_t offset = 0;
        out->count = view_scheduler.size();
        for (size_t i = 0; i < out->count; ++i) {
            const auto &slot = view_scheduler.ordered(i);
            auto &s = out->screens[i];
            s.id = slot.item->name().data();
            s.duration_ms = slot.duration_ms;
            s.active = i < view_scheduler.enabled_count();
            s.theme = slot.item->active_theme().data();
            s.option_count = slot.item->options({out->options + offset, UI_MAX_OPTIONS - offset});
            if (s.option_count > UI_MAX_OPTIONS - offset)
                return ESP_ERR_NO_MEM;
            offset += s.option_count;
            s.theme_count = 0;
            for (auto theme : slot.item->themes())
                s.themes[s.theme_count++] = theme.data();
        }
        return ESP_OK;
    });
}

esp_err_t ui_apply(const ui_settings *settings)
{
    if (!settings)
        return ESP_ERR_INVALID_ARG;
    return submit([=] { return apply(*settings); });
}

esp_err_t ui_next_view()
{
    return submit([] {
        view_scheduler.next_view();
        return ESP_OK;
    });
}

esp_err_t ui_enable_view(const char *name)
{
    if (!name)
        return ESP_ERR_INVALID_ARG;
    return submit([=] { return view_scheduler.enable_view(name) ? ESP_OK : ESP_ERR_NOT_FOUND; });
}

esp_err_t ui_disable_view(const char *name)
{
    if (!name)
        return ESP_ERR_INVALID_ARG;
    return submit([=] { return view_scheduler.disable_view(name) ? ESP_OK : ESP_ERR_NOT_FOUND; });
}

esp_err_t ui_set_option(const char *name, const char *key, int32_t value)
{
    if (!name || !key)
        return ESP_ERR_INVALID_ARG;
    return submit([=] {
        auto *slot = view_scheduler.lookup(name);
        if (!slot)
            return ESP_ERR_NOT_FOUND;
        const ui_option change{key, value};
        return slot->item->configure({&change, 1}, true) ? ESP_OK : ESP_ERR_INVALID_ARG;
    });
}

esp_err_t ui_set_theme(const char *name, const char *theme)
{
    if (!name || !theme)
        return ESP_ERR_INVALID_ARG;
    return submit([=] {
        auto *slot = view_scheduler.lookup(name);
        if (!slot)
            return ESP_ERR_NOT_FOUND;
        return slot->item->set_theme(theme) ? ESP_OK : ESP_ERR_INVALID_ARG;
    });
}

esp_err_t ui_set_duration(const char *name, uint32_t duration)
{
    if (!name)
        return ESP_ERR_INVALID_ARG;
    return submit([=] {
        auto *slot = view_scheduler.lookup(name);
        if (!slot)
            return ESP_ERR_NOT_FOUND;
        slot->duration_ms = duration;
        return ESP_OK;
    });
}

esp_err_t ui_set_priority(const char *name)
{
    if (!name)
        return ESP_ERR_INVALID_ARG;
    return submit([=] { return view_scheduler.set_priority(name) ? ESP_OK : ESP_ERR_NOT_FOUND; });
}

esp_err_t ui_clear_priority()
{
    return submit([] {
        view_scheduler.clear_priority();
        return ESP_OK;
    });
}
