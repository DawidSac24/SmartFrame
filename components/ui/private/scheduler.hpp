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

        std::size_t size() const { return registered_count; }
        std::size_t enabled_count() const { return active_count; }
        view *preferred() const { return priority; }
        bool set_priority(std::string_view name);
        void clear_priority() { priority = nullptr; }
        auto *lookup(std::string_view name)
        {
            auto id = find_registered_view(name);
            return id ? &registry[*id] : nullptr;
        }

        // Report active views in carousel order, then disabled views.
        const auto &ordered(std::size_t index) const
        {
            if (index < active_count)
                return registry[rotation[index]];
            index -= active_count;
            for (std::size_t i = 0; i < registered_count; ++i) {
                if (get_active_view_index(i))
                    continue;
                if (index == 0)
                    return registry[i];
                --index;
            }
            return registry[0];
        }

    private:
        struct entry
        {
            view *item;
            std::uint32_t duration_ms;
            bool ready = true;
        };

        std::array<entry, Capacity> registry{};
        std::size_t registered_count = 0;

        std::array<view_id, Capacity> rotation{};
        std::size_t active_count = 0;
        std::size_t current = 0;

        std::uint32_t displayed_ms = 0;
        view *priority = nullptr;
        view *visible = nullptr;
        bool switching = false;
        view *target() const;

        std::optional<view_id> find_registered_view(std::string_view name) const;
        std::optional<std::size_t> get_active_view_index(view_id id) const;
    };
} // namespace ui

#include "scheduler.tpp"