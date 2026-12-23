#include "custom_image_view.hpp"
#include "custom_image_cache.hpp"
#include "gfx.h"

void smartframe::custom_image_view::draw(std::uint32_t)
{
    if (custom_image::ensure_cached(*this, cache))
        ui::draw_png(cache, 0, 0, 64);
    else
        gfx_draw_text(10, 28, 150, 150, 150, "No Image", FONT_5x8);
}
