#include "weather_view.hpp"
#include "weather_themes.hpp"
#include "theme_registry.hpp"
#include "gfx.h"

namespace smartframe
{
namespace
{
using themes = ui::theme_registry<weather::context, weather::default_theme, weather::compact_theme>;
}

weather_view::weather_view(ui::panel_cache &images) : view(themes::names()), cache(images) {}

void weather_view::enter() { themes::enter(theme_index()); }
void weather_view::theme_changed() { themes::selection_changed(theme_index()); }

void weather_view::leave() { themes::leave(); }

bool weather::context::load_icon() const
{
    const bool ready =
        weather.icon_state == WEA_ICON_NEW_FILE || weather.icon_state == WEA_ICON_DECODED;
    return ready && cache.ensure(owner, weather.icon_version, [this](auto &, auto &) {
        return ui::load_png(cache, "/fs/weather.png", 50);
    });
}

void weather_view::draw(std::uint32_t dt_ms)
{
    weather_dto data{};
    if (weather_get_info(&data) != ESP_OK || !data.is_valid) {
        gfx_draw_text(2, 28, 200, 200, 200, "Loading...", FONT_5x8);
        return;
    }
    weather::context frame{*this, cache, data};
    themes::get(theme_index()).draw(frame, dt_ms);
}
} // namespace smartframe
