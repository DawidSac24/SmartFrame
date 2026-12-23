#pragma once

#include "theme.hpp"
#include "rain_context.hpp"

namespace smartframe::rain
{
    using theme = ui::theme<context>;

    class classic_theme final : public theme
    {
    public:
        constexpr std::string_view name() const override
        {
            return "classic";
        }

        void draw(context &frame,
                  std::uint32_t elapsed_ms) override;
    };
}