#include <algorithm>
#include "image_cache.hpp"
#include "gfx.h"
#include "esp_log.h"
#include <cerrno>
#include <cstdlib>
#include <memory>
#define LODEPNG_NO_COMPILE_CPP
extern "C" {
#include "lodepng.h"
}

namespace ui
{
bool load_png(panel_cache &cache, const char *path, unsigned size)
{
    if (!size || size > 64)
        return false;
    unsigned char *file = nullptr;
    size_t length = 0;
    unsigned error = lodepng_load_file(&file, &length, path);
    std::unique_ptr<unsigned char, decltype(&free)> bytes(file, free);
    if (error || length < 24) {
        if (error != 78 || errno != ENOENT)
            ESP_LOGE("png", "%s read failed: code=%u length=%zu", path, error, length);
        return false;
    }

    unsigned width, height;
    LodePNGState state;
    lodepng_state_init(&state);
    error = lodepng_inspect(&width, &height, &state, file, length);
    lodepng_state_cleanup(&state);
    if (error || width < size || height < size || width > 16384 / height) {
        ESP_LOGE("png", "%s invalid header or dimensions: code=%u", path, error);
        return false;
    }

    unsigned char *image = nullptr;
    error = lodepng_decode32(&image, &width, &height, file, length);
    std::unique_ptr<unsigned char, decltype(&free)> rgba(image, free);
    if (error) {
        ESP_LOGE("png", "%s decode failed: code=%u length=%zu", path, error, length);
        return false;
    }

    cache.opacity.fill(0);
    for (unsigned y = 0; y < size; ++y) {
        for (unsigned x = 0; x < size; ++x) {
            unsigned i = y * size + x;
            unsigned src = (y + (height - size) / 2) * width + x + (width - size) / 2;
            std::copy_n(image + src * 4, 3, cache.rgb.data() + i * 3);
            if (image[src * 4 + 3] >= (size == 50 ? 128 : 129))
                cache.opacity[i / 8] |= 1u << (i % 8);
        }
    }
    return true;
}

void draw_png(const panel_cache &cache, int x, int y, int size)
{
    if (size <= 0 || size > 64)
        return;
    for (int i = 0; i < size * size; ++i) {
        if (cache.opacity[i / 8] & (1u << (i % 8))) {
            const auto *p = cache.rgb.data() + 3 * i;
            gfx_draw_pixel(x + i % size, y + i / size, p[0], p[1], p[2]);
        }
    }
}
} // namespace ui
