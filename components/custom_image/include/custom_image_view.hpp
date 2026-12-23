#pragma once
#include "view.hpp"
#include "image_cache.hpp"

namespace smartframe {
class custom_image_view final : public ui::view {
public:
    explicit custom_image_view(ui::panel_cache &images) : cache(images) {}
    std::string_view name() const override { return "custom_img"; }
    void draw(std::uint32_t elapsed_ms) override;

private:
    ui::panel_cache &cache;
};
}
