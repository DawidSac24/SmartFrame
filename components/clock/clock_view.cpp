#include "clock_view.hpp"
#include "clock_themes.hpp"
#include "theme_registry.hpp"
#include "gfx.h"

namespace smartframe::clock
{
    namespace
    {
        using themes = ui::theme_registry<
            context,
            round_theme,
            digital_theme,
            square_theme>;
    }

    view::view() : ui::view(themes::names()) {}

    void view::enter() { themes::enter(theme_index()); }
    void view::leave() { themes::leave(); }
    void view::theme_changed() { themes::selection_changed(theme_index()); }

    void view::draw(std::uint32_t elapsed_ms)
    {
        context frame{};
        const auto now = std::time(nullptr);

        if (!localtime_r(&now, &frame.time) ||
            frame.time.tm_year < 120)
        {
            gfx_draw_text(17, 28, 255, 255, 255,
                          "--:--", FONT_5x8);
            return;
        }

        themes::get(theme_index()).draw(frame, elapsed_ms);
    }
}