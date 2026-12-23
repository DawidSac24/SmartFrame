#include "clock_themes.hpp"
#include "gfx.h"

namespace smartframe::clock
{
    void digital_theme::draw(context &frame, std::uint32_t)
    {
        char text[6];
        if (std::strftime(text, sizeof(text), "%H:%M", &frame.time))
            gfx_draw_text(12, 24, 255, 255, 255, text, FONT_8x16);
    }
}
