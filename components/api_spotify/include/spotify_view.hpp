#pragma once
#include "view.hpp"
#include "image_cache.hpp"
#include "api_spotify.h"

namespace smartframe {
class spotify_view final : public ui::view {
public:
    explicit spotify_view(ui::panel_cache &images) : view(styles), cache(images)
    {
        set_theme("spinning_disk");
    }

    std::string_view name() const override { return "spotify"; }
    bool available(std::uint32_t elapsed_ms) override;
    void enter() override;
    void leave() override;
    bool exiting() const override { return leaving; }
    void draw(std::uint32_t elapsed_ms) override;

private:
    static constexpr std::string_view styles[] = {"default", "square", "disk", "spinning_disk"};
    ui::panel_cache &cache;
    spotify_track_dto track{};
    std::uint32_t grace_ms = 0;
    std::uint32_t displayed_version = 0;
    bool leaving = false;
    bool has_art = false;
    bool measured = false;
    float current_angle = 0;
    float current_arm_angle = 0;
    float disk_y = 64;
    float text_scroll_x = 4;
    std::uint16_t dominant_bin = 0;

    bool is_disk() const;
    bool load_art();
    void measure_background();
    void draw_disk(float dt_ms);
    void draw_square(float dt_ms);
    void get_pixel(int x, int y, uint8_t *r, uint8_t *g, uint8_t *b) const;
};
}
