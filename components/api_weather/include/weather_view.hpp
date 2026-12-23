#pragma once
#include "view.hpp"
#include "image_cache.hpp"

namespace smartframe
{
class weather_view final : public ui::view
{
  public:
    explicit weather_view(ui::panel_cache &images);
    std::string_view name() const override { return "weather"; }
    void enter() override;
    void leave() override;
    void draw(std::uint32_t elapsed_ms) override;

  private:
    void theme_changed() override;
    ui::panel_cache &cache;
};
} // namespace smartframe
