#pragma once

#include "view.hpp"

namespace smartframe
{
    class clock_view final : public ui::view
    {
    public:
        std::string_view name() const override { return "clock"; }
        static constexpr std::string_view faces[] = {"round"};
        clock_view() : view(faces) {}
        void draw(std::uint32_t elapsed_ms) override;
    };
}
