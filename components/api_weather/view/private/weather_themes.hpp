#pragma once
#include "weather_context.hpp"
#include "theme.hpp"

namespace smartframe::weather
{
using theme = ui::theme<context>;

class default_theme final : public theme
{
  public:
    constexpr std::string_view name() const override { return "default"; }
    void draw(context &frame, std::uint32_t dt_ms) override;
    void enter() override { anim_timer = drop_offset = snow_offset = 0; }

  private:
    float anim_timer = 0;
    float drop_offset = 0;
    float snow_offset = 0;
};

class compact_theme final : public theme
{
  public:
    constexpr std::string_view name() const override { return "compact"; }
    void draw(context &frame, std::uint32_t dt_ms) override;
};
} // namespace smartframe::weather
