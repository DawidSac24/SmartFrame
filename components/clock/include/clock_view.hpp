#pragma once

#include "view.hpp"

namespace smartframe
{
    class clock_view final : public ui::view
    {
    public:
        std::string_view name() const override { return "clock"; }
        std::string_view active_theme() const override { return "round"; }
        void draw(std::uint32_t elapsed_ms) override;
    };
}
