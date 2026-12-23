#include "spotify_themes.hpp"
#include "gfx.h"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace smartframe::spotify
{
void disk_base::enter()
{
    leaving = false;
    disk_y = 64;
    current_arm_angle = 0;
    current_angle = 0;
    has_art = false;
}

void disk_base::draw(context &frame, std::uint32_t dt_ms)
{
    const auto &track = frame.track;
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
            has_art = frame.load_cover();
            if (!has_art)
                return;
            displayed_version = track.cover_version;
        }
    } else if (disk_y > 0) {
        disk_y = std::max(0.0f, disk_y - slide_step);
    } else {
        current_arm_angle = track.is_playing ? std::min(0.5f, current_arm_angle + arm_step)
                                             : std::max(0.0f, current_arm_angle - arm_step);
    }
    int d_y_offset = (int)disk_y;

    if (d_y_offset < 64 && has_art) {
        // ONLY spin if theme spins, track is playing, AND arm is actually on the record
        if (spinning && track.is_playing && current_arm_angle > 0.48f) {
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

                        frame.get_pixel(src_x, src_y, &r, &g, &b);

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
} // namespace smartframe::spotify
