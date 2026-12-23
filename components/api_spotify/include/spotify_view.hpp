#pragma once
#include "view.hpp"
#include "image_cache.hpp"
#include "api_spotify.h"

namespace smartframe
{
class spotify_view final : public ui::view
{
  public:
    explicit spotify_view(ui::panel_cache &images);
    std::string_view name() const override { return "spotify"; }
    void enter() override;
    void leave() override;
    bool available(std::uint32_t elapsed_ms) override;
    bool exiting() const override;
    void draw(std::uint32_t elapsed_ms) override;

  private:
    void theme_changed() override;
    ui::panel_cache &cache;
    spotify_track_dto track{};
    std::uint32_t grace_ms = 0;
    std::size_t outgoing = 0;
};
} // namespace smartframe
