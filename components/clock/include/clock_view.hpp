#pragma once

#include "view.hpp"

namespace smartframe::clock
{
    class view final : public ui::view
    {
    public:
        view();
        std::string_view name() const override { return "clock"; }
        void enter() override;
        void leave() override;
        void draw(std::uint32_t elapsed_ms) override;

    private:
        void theme_changed() override;
    };
}
