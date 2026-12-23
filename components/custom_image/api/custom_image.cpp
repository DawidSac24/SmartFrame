#include "custom_image.h"
#include "custom_image_cache.hpp"
#include "esp_log.h"
#include <atomic>
#include <cerrno>
#include <cstdio>
#include <cstring>

static std::atomic_uint32_t generation{0};

void custom_image_changed(void)
{
    ++generation;
}

static bool read_image(ui::panel_cache &cache)
{
    FILE *file = fopen(CUSTOM_IMAGE_PATH, "rb");
    if (!file) {
        if (errno == ENOENT)
            return ui::load_png(cache, CUSTOM_IMAGE_LEGACY, 64);
        ESP_LOGE("custom_image", "Open failed: errno=%d", errno);
        return false;
    }

    char header[4];
    if (fread(header, 1, sizeof(header), file) != sizeof(header) ||
        memcmp(header, CUSTOM_IMAGE_MAGIC, sizeof(header)) != 0) {
        fclose(file);
        return ui::load_png(cache, CUSTOM_IMAGE_PATH, 64);
    }

    static_assert(sizeof(header) + sizeof(cache.rgb) + sizeof(cache.opacity) == CUSTOM_IMAGE_BYTES);
    const bool complete = fread(cache.rgb.data(), 1, cache.rgb.size(), file) == cache.rgb.size() &&
                          fread(cache.opacity.data(), 1, cache.opacity.size(), file) == cache.opacity.size();
    fclose(file);
    if (!complete)
        ESP_LOGE("custom_image", "Incomplete frame on disk");
    return complete;
}

bool smartframe::custom_image::ensure_cached(const ui::view &owner, ui::panel_cache &cache)
{
    return cache.ensure(owner, generation.load(), [&cache](auto &, auto &) {
        return read_image(cache);
    });
}
