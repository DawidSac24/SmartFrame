#include "rain_view.hpp"

#include "rain_themes.hpp"
#include "rain_settings.hpp"
#include "theme_registry.hpp"

#include <algorithm>

namespace smartframe::rain
{
    namespace
    {
        using themes = ui::theme_registry<context, classic_theme>;
    }
    view::view() : ui::view(themes::names())
    {
    }

    std::size_t view::options(std::span<ui_option> out) const
    {
        const auto &c = config_.color;
        const ui_option values[] = {
            {"min_drops", config_.min_drops}, {"max_drops", config_.max_drops},
            {"min_length", config_.min_length}, {"max_length", config_.max_length},
            {"min_speed", config_.min_speed}, {"max_speed", config_.max_speed},
            {"min_angle", config_.min_angle}, {"max_angle", config_.max_angle},
            {"color", (c.r << 16) | (c.g << 8) | c.b}
        };
        if (out.size() >= std::size(values))
            std::copy_n(values, std::size(values), out.begin());
        return std::size(values);
    }

    bool view::configure(std::span<const ui_option> changes, bool commit)
    {
        auto next = config_;
        bool reset = false;
        for (const auto &[name, value] : changes)
        {
            if (!name)
                return false;
            const std::string_view key{name};
            if (key == "color")
            {
                if (value < 0 || value > 0xffffff)
                    return false;
                next.color = {static_cast<std::uint8_t>(value >> 16),
                              static_cast<std::uint8_t>(value >> 8),
                              static_cast<std::uint8_t>(value)};
                continue;
            }

            // Check before narrowing to the simulation's byte-sized fields.
            if (key == "min_angle" || key == "max_angle")
            {
                if (value < -60 || value > 60)
                    return false;
                auto &field = key == "min_angle" ? next.min_angle : next.max_angle;
                reset |= field != value;
                field = static_cast<std::int8_t>(value);
                continue;
            }
            if (value < 1 || value > 255)
                return false;
            std::uint8_t *field;
            if (key == "min_drops") field = &next.min_drops;
            else if (key == "max_drops") field = &next.max_drops;
            else if (key == "min_length") field = &next.min_length;
            else if (key == "max_length") field = &next.max_length;
            else if (key == "min_speed") field = &next.min_speed;
            else if (key == "max_speed") field = &next.max_speed;
            else return false;
            reset |= *field != value;
            *field = static_cast<std::uint8_t>(value);
        }
        if (!simulation::valid(next))
            return false;
        if (commit)
        {
            config_ = next;
            if (reset)
                simulation_.reset(config_);
        }
        return true;
    }

    void view::enter()
    {
        simulation_.reset(config_);

        themes::enter(theme_index());
    }
    void view::leave()
    {
        themes::leave();
    }
    void view::theme_changed()
    {
        themes::selection_changed(theme_index());
    }

    void view::draw(std::uint32_t elapsed_ms)
    {
        simulation_.update(elapsed_ms, config_);

        context frame{
            .droplets = simulation_.particles(),
            .direction = simulation_.direction(),
            .config = config_};

        themes::get(theme_index()).draw(frame, elapsed_ms);
    }
}