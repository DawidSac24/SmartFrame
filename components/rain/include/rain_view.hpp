#pragma once

#include "view.hpp"
#include "rain_simulation.hpp"

namespace smartframe::rain
{
    class view final : public ui::view
    {
    public:
        view();
        std::string_view name() const override { return "rain"; }
        std::size_t options(std::span<ui_option> out) const override;
        bool configure(std::span<const ui_option> changes, bool commit) override;
        void enter() override;
        void leave() override;
        void draw(std::uint32_t elapsed_ms) override;

    private:
        void theme_changed() override;

        simulation simulation_;
        settings config_{};
    };
}