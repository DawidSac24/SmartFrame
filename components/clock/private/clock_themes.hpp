#pragma once

#include "theme.hpp"
#include "clock_context.hpp"

namespace smartframe::clock
{

    using theme = ui::theme<context>;

    class round_theme final : public theme
    {
    public:
        constexpr std::string_view name() const override
        {
            return "round";
        }

        void draw(context &frame,
                  std::uint32_t elapsed_ms) override;
    };

    void draw_hands(const std::tm &local);

    class square_theme final : public theme
    {
    public:
        constexpr std::string_view name() const override
        {
            return "square";
        }

        void draw(context &frame, std::uint32_t elapsed_ms) override;
    };

    class digital_theme final : public theme
    {
    public:
        constexpr std::string_view name() const override
        {
            return "digital";
        }

        void draw(context &frame,
                  std::uint32_t elapsed_ms) override;
    };

}
