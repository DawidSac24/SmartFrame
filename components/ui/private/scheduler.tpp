namespace ui
{
    template <std::size_t Capacity>
    bool scheduler<Capacity>::register_view(
        view &item,
        std::uint32_t duration_ms)
    {
        if (registered_count == Capacity)
            return false;

        for (std::size_t i = 0; i < registered_count; ++i)
        {
            if (registry[i].item == &item || registry[i].item->name() == item.name())
                return false;
        }

        registry[registered_count++] = {&item, duration_ms};

        return true;
    }

    template <std::size_t Capacity>
    bool scheduler<Capacity>::enable_view(std::string_view name)
    {
        auto id = find_registered_view(name);

        if (!id)
            return false;

        if (get_active_view_index(*id))
            return true;

        rotation[active_count++] = *id;

        return true;
    }

    template <std::size_t Capacity>
    bool scheduler<Capacity>::disable_view(std::string_view name)
    {
        auto id = find_registered_view(name);

        if (!id)
            return false;

        const auto active_index = get_active_view_index(*id);

        if (!active_index)
            return true;

        for (std::size_t i = *active_index; i + 1 < active_count; ++i)
            rotation[i] = rotation[i + 1];

        if (*active_index == current)
            displayed_ms = 0;

        --active_count;

        if (*active_index < current)
            --current;
        else if (current == active_count)
            current = 0;

        return true;
    }

    template <std::size_t Capacity>
    bool scheduler<Capacity>::set_priority(std::string_view name)
    {
        auto *slot = lookup(name);
        if (!slot)
            return false;
        priority = slot->item;
        return true;
    }

    template <std::size_t Capacity>
    view *scheduler<Capacity>::target() const
    {
        for (std::size_t i = 0; priority && i < active_count; ++i) {
            const auto &slot = registry[rotation[i]];
            if (slot.item == priority && slot.ready)
                return priority;
        }
        if (!active_count)
            return nullptr;
        const auto &slot = registry[rotation[current]];
        return slot.ready ? slot.item : nullptr;
    }

    template <std::size_t Capacity>
    void scheduler<Capacity>::update(std::uint32_t elapsed_ms)
    {
        for (std::size_t i = 0; i < active_count; ++i) {
            auto &slot = registry[rotation[i]];
            slot.ready = slot.item->available(elapsed_ms);
        }
        if (!active_count || switching)
            return;

        if (!registry[rotation[current]].ready)
            next_view();
        auto *selected = target();
        if (!selected || selected == priority || selected != visible || active_count < 2)
            return;

        const auto duration_ms = registry[rotation[current]].duration_ms;
        if (duration_ms == 0)
            return;
        if (displayed_ms >= duration_ms || elapsed_ms >= duration_ms - displayed_ms)
            next_view();
        else
            displayed_ms += elapsed_ms;
    }

    template <std::size_t Capacity>
    void scheduler<Capacity>::draw(std::uint32_t elapsed_ms)
    {
        auto *selected = target();
        if (visible && visible != selected && !switching) {
            visible->leave();
            switching = true;
        }
        // Keep the cache with the outgoing view until its final frame.
        if (switching && visible->exiting()) {
            visible->draw(elapsed_ms);
            return;
        }
        if (switching || visible != selected) {
            visible = selected;
            switching = false;
            if (visible)
                visible->enter();
        }
        if (visible)
            visible->draw(elapsed_ms);
    }

    template <std::size_t Capacity>
    void scheduler<Capacity>::next_view()
    {
        displayed_ms = 0;
        for (std::size_t i = 0; i < active_count; ++i) {
            current = (current + 1) % active_count;
            if (registry[rotation[current]].ready)
                break;
        }
    }

    template <std::size_t Capacity>
    auto scheduler<Capacity>::find_registered_view(std::string_view name) const
        -> std::optional<view_id>
    {
        for (std::size_t i = 0; i < registered_count; ++i)
        {
            if (registry[i].item->name() == name)
                return static_cast<view_id>(i);
        }

        return std::nullopt;
    }

    template <std::size_t Capacity>
    auto scheduler<Capacity>::get_active_view_index(view_id id) const
        -> std::optional<std::size_t>
    {
        for (std::size_t i = 0; i < active_count; ++i)
        {
            if (rotation[i] == id)
                return i;
        }
        return std::nullopt;
    }
} // namespace ui
