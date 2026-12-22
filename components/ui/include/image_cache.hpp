#pragma once
#include <array>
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

            owner = nullptr;
            opacity.fill(0xff);
            if (!load(rgb, opacity))
                return false;

            owner = &source;
            generation = version;
            return true;
        }

    private:
        const view *owner = nullptr;
        std::uint32_t generation = 0;
    };

    using panel_cache = image_cache<64, 64>;
}