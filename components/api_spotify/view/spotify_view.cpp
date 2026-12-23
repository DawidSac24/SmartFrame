#include "spotify_view.hpp"
#include "spotify_themes.hpp"
#include "theme_registry.hpp"
#include "gfx.h"

namespace smartframe
{
namespace
{
using themes = ui::theme_registry<spotify::context, spotify::default_theme, spotify::square_theme,
                                  spotify::disk_theme, spotify::spinning_disk_theme>;
}

spotify_view::spotify_view(ui::panel_cache &images) : view(themes::names()), cache(images)
{
    set_theme("spinning_disk");
}

void spotify_view::enter()
{
    outgoing = themes::count;
    themes::enter(theme_index());
}
void spotify_view::theme_changed() { themes::selection_changed(theme_index()); }
bool spotify_view::available(std::uint32_t elapsed_ms)
{
    spotify_track_dto latest{};
    if (spotify_get_track_info(&latest) == ESP_OK &&
        (latest.cover_state == SP_COVER_NEW_FILE || latest.cover_state == SP_COVER_DECODED)) {
        track = latest;
        grace_ms = 10000;
    } else {
        grace_ms -= std::min(grace_ms, elapsed_ms);
    }
    return grace_ms != 0;
}

void spotify_view::leave()
{
    // Keep drawing this disk even if a new selection arrives during its exit.
    outgoing = theme_index();
    themes::leave();
}

bool spotify_view::exiting() const { return outgoing < themes::count && themes::get(outgoing).exiting(); }

bool spotify::context::load_cover() const
{
    if (cache.ensure(owner, track.cover_version, [](auto &rgb, auto &) {
            return gfx_decode_jpeg("/fs/album.jpg", rgb.data(), rgb.size()) == ESP_OK;
        }))
        return true;
    gfx_draw_text(8, 28, 180, 180, 180, "No cover", FONT_5x8);
    return false;
}

void spotify_view::draw(std::uint32_t dt_ms)
{
    spotify::context frame{*this, cache, track};
    themes::get(exiting() ? outgoing : theme_index()).draw(frame, dt_ms);
}
} // namespace smartframe
