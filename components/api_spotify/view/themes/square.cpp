#include "spotify_themes.hpp"
#include "gfx.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace smartframe::spotify
{
void square_theme::measure_background(const context &frame)
{
    uint8_t r, g, b;
    uint8_t hist[1024] = {0};
    uint8_t max_count = 0;
    dominant_bin = 0;

    for (int y = 0; y < 64; y += 4) {
        for (int x = 0; x < 64; x += 4) {
            frame.get_pixel(x, y, &r, &g, &b);

            // Compress 24-bit color into 10-bit
            uint16_t bin = ((r >> 5) << 7) | ((g >> 4) << 3) | (b >> 5);
            if (hist[bin] < 255)
                hist[bin]++;

            // Track the winner dynamically
            if (hist[bin] > max_count) {
                max_count = hist[bin];
                dominant_bin = bin;
            }
        }
    }

    measured = true;
}

void square_theme::draw(context &frame, std::uint32_t dt_ms)
{
    if (!frame.load_cover())
        return;
    const auto &track = frame.track;
    if (!measured || displayed_version != track.cover_version) {
        measure_background(frame);
        displayed_version = track.cover_version;
        text_scroll_x = 4;
    }
    uint8_t r, g, b;
    uint8_t bg_r = 0, bg_g = 0, bg_b = 0;

    // Reconstruct the winning 10-bit color back to 24-bit
    bg_r = (((dominant_bin >> 7) & 0x07) << 5) | 16;
    bg_g = (((dominant_bin >> 3) & 0x0F) << 4) | 8;
    bg_b = ((dominant_bin & 0x07) << 5) | 16;

    for (int y = 0; y < 64; y++) {
        for (int x = 0; x < 64; x++)
            gfx_draw_pixel(x, y, bg_r, bg_g, bg_b);
    }

    int art_size = 52, art_offset_x = 6, art_offset_y = 2;
    for (int y = 0; y < art_size; y++) {
        for (int x = 0; x < art_size; x++) {
            frame.get_pixel(x + 6, y + 6, &r, &g, &b);
            gfx_draw_pixel(x + art_offset_x, y + art_offset_y, r, g, b);
        }
    }

    uint8_t text_c = ((bg_r * 299 + bg_g * 587 + bg_b * 114) / 1000 > 128) ? 0 : 255;
    int text_len = strlen(track.track_name), text_width = text_len * 6, text_x;
    if (text_width <= 64)
        text_x = (64 - text_width) / 2;
    else {
        text_scroll_x -= (dt_ms / 1000.0f) * 18.0f;
        if (text_scroll_x < -text_width)
            text_scroll_x = 64.0f;
        text_x = (int)text_scroll_x;
    }

    uint8_t shadow_c = (text_c == 255) ? 0 : 255;
    gfx_draw_text(text_x + 1, art_size + 5, shadow_c, shadow_c, shadow_c, track.track_name,
                  FONT_5x8);
    gfx_draw_text(text_x, art_size + 4, text_c, text_c, text_c, track.track_name, FONT_5x8);

    if (!track.is_playing) {
        for (int i = 0; i < 4; i++) {
            gfx_draw_line(26 + i, 22, 26 + i, 34, 255, 255, 255); // Left bar
            gfx_draw_line(34 + i, 22, 34 + i, 34, 255, 255, 255); // Right bar
        }
    }
}
} // namespace smartframe::spotify
