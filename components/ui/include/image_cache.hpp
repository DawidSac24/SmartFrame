#pragma once
#include <array>
#include "esp_timer.h"
#include <cstddef>
#include <cstdint>

namespace ui
{
    class view;

    template <std::size_t Width, std::size_t Height>
    struct image_cache
    {
        image_cache() = default;
        image_cache(const image_cache &) = delete;
        image_cache &operator=(const image_cache &) = delete;

        static constexpr std::size_t pixels = Width * Height;

        std::array<std::uint8_t, pixels * 3> rgb{};
        std::array<std::uint8_t, (pixels + 7) / 8> opacity{};

        // A failed load leaves the cache invalid for the next draw.
        template <typename Loader>
        bool ensure(const view &source, std::uint32_t version, Loader load)
        {
            if (owner == &source && generation == version)
                return true;

            if (failed == &source && generation == version && esp_timer_get_time() < retry_us)
                return false;
            owner = nullptr;
            opacity.fill(0xff);
            if (!load(rgb, opacity)) {
                failed = &source;
                generation = version;
                retry_us = esp_timer_get_time() + 5000000;
                return false;
            }
            failed = nullptr;

            owner = &source;
            generation = version;
            return true;
        }

    private:
        const view *failed = nullptr;
        std::int64_t retry_us = 0;
        const view *owner = nullptr;
        std::uint32_t generation = 0;
    };

    using panel_cache = image_cache<64, 64>;

    bool load_png(panel_cache &cache, const char *path, unsigned size);
    void draw_png(const panel_cache &cache, int x, int y, int size);
}