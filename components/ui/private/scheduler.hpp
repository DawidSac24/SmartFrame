#pragma once
#include "view.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <optional>

namespace ui
{
    template <std::size_t Capacity>
    class scheduler
    {
        static_assert(Capacity > 0 && Capacity <= 255);
        using view_id = std::uint8_t;

    public:
        bool register_view(view &item, std::uint32_t duration_ms);

        bool enable_view(std::string_view name);
        bool disable_view(std::string_view name);

        void update(std::uint32_t elapsed_ms);
        void draw(std::uint32_t elapsed_ms);
        void next_view();

    private:
        struct entry
        {
            view *item;
            std::uint32_t duration_ms;
        };

        std::array<entry, Capacity> registry{};
        std::size_t registered_count = 0;

        std::array<view_id, Capacity> rotation{};
        std::size_t active_count = 0;
        std::size_t current = 0;

        std::uint32_t displayed_ms = 0;
        view *priority = nullptr;

        std::optional<view_id> find_registered_view(std::string_view name) const;
        std::optional<std::size_t> get_active_view_index(view_id id) const;
    };
} // namespace ui

#include "scheduler.tpp"