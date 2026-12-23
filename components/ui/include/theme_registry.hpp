#pragma once

#include <array>
#include <cassert>
#include <concepts>
#include <cstddef>
#include <span>
#include <string_view>
#include <tuple>

#include "theme.hpp"

namespace ui
{
    template <typename Context, typename... Themes>
    class theme_registry
    {
        using base_theme = theme<Context>;

    public:
        static constexpr std::size_t count = sizeof...(Themes);

        static_assert(count > 0, "A registry needs at least one theme");
        static_assert((std::derived_from<Themes, base_theme> && ...),
                      "All themes must inherit from theme<Context>");

        static constexpr std::span<const std::string_view> names()
        {
            return theme_names;
        }

        static base_theme &get(std::size_t index)
        {
            assert(index < count);
            return *lookup[index];
        }

        static void enter(std::size_t index)
        {
            auto &next = get(index);
            if (active == &next)
                return;
            leave();
            active = &next;
            active->enter();
        }

        static void leave()
        {
            if (active) {
                active->leave();
                active = nullptr;
            }
        }

        static void selection_changed(std::size_t index)
        {
            // Hidden views apply their selection on the next scheduler entry.
            if (active)
                enter(index);
        }

    private:
        inline static base_theme *active = nullptr;
        // Each registry specialization shares one instance of each theme.
        inline static constinit std::tuple<Themes...> instances{};
        static constexpr std::array<base_theme *, count> lookup = {
            &std::get<Themes>(instances)...};
        static constexpr std::array<std::string_view, count> theme_names = {
            Themes{}.name()...};
    };
}
