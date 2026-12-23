#pragma once
#include "spotify_context.hpp"
#include "theme.hpp"

namespace smartframe::spotify
{
using theme = ui::theme<context>;

class default_theme final : public theme
{
  public:
    constexpr std::string_view name() const override { return "default"; }
    void draw(context &frame, std::uint32_t dt_ms) override;
};

class square_theme final : public theme
{
  public:
    constexpr std::string_view name() const override { return "square"; }
    void draw(context &frame, std::uint32_t dt_ms) override;
    void enter() override { measured = false; }

  private:
    void measure_background(const context &frame);
    float text_scroll_x = 4;
    std::uint32_t displayed_version = 0;
    std::uint16_t dominant_bin = 0;
    bool measured = false;
};
class disk_base : public theme
{
  public:
    void enter() override;
    void leave() override { leaving = disk_y < 64; }
    bool exiting() const override { return leaving; }
    void draw(context &frame, std::uint32_t dt_ms) override;

  protected:
    constexpr explicit disk_base(bool spin) : spinning(spin) {}

  private:
    const bool spinning;
    bool leaving = false;
    bool has_art = false;
    std::uint32_t displayed_version = 0;
    float current_angle = 0;
    float current_arm_angle = 0;
    float disk_y = 64;
};

class disk_theme final : public disk_base
{
  public:
    constexpr disk_theme() : disk_base(false) {}
    constexpr std::string_view name() const override { return "disk"; }
};

class spinning_disk_theme final : public disk_base
{
  public:
    constexpr spinning_disk_theme() : disk_base(true) {}
    constexpr std::string_view name() const override { return "spinning_disk"; }
};
} // namespace smartframe::spotify
