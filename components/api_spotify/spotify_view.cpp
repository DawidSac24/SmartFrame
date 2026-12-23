#include "spotify_view.hpp"
#include "gfx.h"
#include <math.h>
#include <cstring>

namespace smartframe
{
bool spotify_view::available(std::uint32_t elapsed_ms)
{
    spotify_track_dto latest{};
    if (spotify_get_track_info(&latest) == ESP_OK &&
        (latest.cover_state == SP_COVER_NEW_FILE || latest.cover_state == SP_COVER_DECODED)) {
        if (std::strcmp(track.track_name, latest.track_name))
            text_scroll_x = 4;
        track = latest;
        grace_ms = 10000;
    } else {
        grace_ms -= std::min(grace_ms, elapsed_ms);
    }
    return grace_ms != 0;
}

bool spotify_view::is_disk() const
{
    return active_theme() == "disk" || active_theme() == "spinning_disk";
}

void spotify_view::enter()
{
    leaving = false;
    disk_y = 64;
    current_arm_angle = 0;
    has_art = false;
}

void spotify_view::leave() { leaving = is_disk() && has_art; }

void spotify_view::get_pixel(int x, int y, uint8_t *r, uint8_t *g, uint8_t *b) const
{
    const auto *p = cache.rgb.data() + (y * 64 + x) * 3;
    *r = p[0];
    *g = p[1];
    *b = p[2];
}

bool spotify_view::load_art()
{
    has_art = cache.ensure(*this, track.cover_version, [](auto &rgb, auto &) {
        return gfx_decode_jpeg("/fs/album.jpg", rgb.data(), rgb.size()) == ESP_OK;
    });
    if (!has_art) {
        gfx_draw_text(8, 28, 180, 180, 180, "No cover", FONT_5x8);
        return false;
    }
    displayed_version = track.cover_version;
    measured = false;
    return true;
}

void spotify_view::measure_background()
{
    uint8_t r, g, b;
    uint8_t hist[1024] = {0};
    uint8_t max_count = 0;
    dominant_bin = 0;

    for (int y = 0; y < 64; y += 4) {
        for (int x = 0; x < 64; x += 4) {
            get_pixel(x, y, &r, &g, &b);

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

void spotify_view::draw(std::uint32_t dt_ms)
{
    if (is_disk() || leaving) {
        draw_disk(dt_ms);
        return;
    }
    if ((!has_art || displayed_version != track.cover_version) && !load_art())
        return;
    if (active_theme() == "square") {
        draw_square(dt_ms);
        return;
    }
    gfx_draw_screen(cache.rgb.data());
    if (!track.is_playing) {
        for (int i = 0; i < 4; ++i) {
            gfx_draw_line(26 + i, 26, 26 + i, 38, 255, 255, 255);
            gfx_draw_line(34 + i, 26, 34 + i, 38, 255, 255, 255);
        }
    }
}

void spotify_view::draw_square(float dt_ms)
{
    uint8_t r, g, b;
    if (!measured)
        measure_background();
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
            get_pixel(x + 6, y + 6, &r, &g, &b);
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

void spotify_view::draw_disk(float dt_ms)
{
    const float arm_step = dt_ms * 0.0004f;
    const float slide_step = dt_ms * 0.045f;
    if (leaving || !has_art || displayed_version != track.cover_version) {
        current_arm_angle = std::max(0.0f, current_arm_angle - arm_step);
        if (current_arm_angle == 0)
            disk_y = std::min(64.0f, disk_y + slide_step);
        if (disk_y == 64) {
            if (leaving) {
                leaving = false;
                return;
            }
            if (!load_art())
                return;
        }
    } else if (disk_y > 0) {
        disk_y = std::max(0.0f, disk_y - slide_step);
    } else {
        current_arm_angle = track.is_playing ? std::min(0.5f, current_arm_angle + arm_step)
                                             : std::max(0.0f, current_arm_angle - arm_step);
    }
    int d_y_offset = (int)disk_y;

    // 3. Draw the Record
    if (d_y_offset < 64 && has_art) {
        // ONLY spin if theme spins, track is playing, AND arm is actually on the record
        if (active_theme() == "spinning_disk" && track.is_playing && current_arm_angle > 0.48f) {
            current_angle += (dt_ms / 1000.0f) * 0.4f;
            if (current_angle > 2 * M_PI)
                current_angle -= 2 * M_PI;
        }

        float c = cos(current_angle);
        float s = sin(current_angle);
        uint8_t r, g, b;

        for (int y = 0; y < 64; y++) {
            int screen_y = y + d_y_offset;
            if (screen_y >= 64)
                break;

            for (int x = 0; x < 64; x++) {
                float dx = x - 32;
                float dy = y - 32;
                float dist_sq = dx * dx + dy * dy;

                if (dist_sq <= 30 * 30) {
                    if (dist_sq <= 4 * 4) {
                        gfx_draw_pixel(x, screen_y, 20, 20, 20); // Spindle
                    } else {
                        int src_x = 32 + (int)(dx * c - dy * s);
                        int src_y = 32 + (int)(dx * s + dy * c);

                        get_pixel(src_x, src_y, &r, &g, &b);

                        if (dist_sq > 25 * 25 && (int)(dist_sq) % 3 == 0) {
                            r /= 2;
                            g /= 2;
                            b /= 2; // Grooves
                        }
                        gfx_draw_pixel(x, screen_y, r, g, b);
                    }
                }
            }
        }
    }

    // 4. Always draw arm
    int pivot_x = 61;
    int pivot_y = -2;
    int arm_length = 28;
    int needle_x = pivot_x - (int)(arm_length * sin(current_arm_angle));
    int needle_y = pivot_y + (int)(arm_length * cos(current_arm_angle));

    gfx_draw_line(pivot_x, pivot_y, needle_x, needle_y, 180, 180, 180);
    gfx_draw_line(pivot_x + 1, pivot_y, needle_x + 1, needle_y, 100, 100, 100);
    gfx_draw_line(needle_x - 1, needle_y - 1, needle_x + 1, needle_y + 1, 80, 80, 80);
    gfx_draw_line(needle_x - 1, needle_y, needle_x + 1, needle_y + 2, 50, 50, 50);
}

} // namespace smartframe
