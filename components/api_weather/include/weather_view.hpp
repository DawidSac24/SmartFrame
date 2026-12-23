#pragma once
#include "view.hpp"
#include "image_cache.hpp"

namespace smartframe {
class weather_view final : public ui::view {
public:
    explicit weather_view(ui::panel_cache &images) : view(styles), cache(images) {}
    std::string_view name() const override { return "weather"; }
    void draw(std::uint32_t elapsed_ms) override;

private:
    static constexpr std::string_view styles[] = {"default", "compact"};
    ui::panel_cache &cache;
};
}
