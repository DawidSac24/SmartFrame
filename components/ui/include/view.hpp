#pragma once

#include "ui_option.h"
#include <algorithm>
#include <cstdint>
#include <span>
#include <string_view>

namespace ui {
class view {
public:
    // IDs and theme names must be static, null-terminated literals for the C API.
    virtual std::string_view name() const = 0;
    virtual void draw(std::uint32_t elapsed_ms) = 0;
    virtual bool available(std::uint32_t) { return true; }
    virtual void enter() {}
    virtual void leave() {}
    virtual bool exiting() const { return false; }

    // Return the required count and write only when the output fits.
    virtual std::size_t options(std::span<ui_option>) const { return 0; }
    virtual bool configure(std::span<const ui_option> changes, bool commit)
    {
        return changes.empty();
    }

    auto themes() const { return choices; }
    auto active_theme() const { return choices[selected]; }

    bool set_theme(std::string_view name)
    {
        auto it = std::find(choices.begin(), choices.end(), name);
        if (it == choices.end())
            return false;
        const auto index = static_cast<std::size_t>(it - choices.begin());
        if (index != selected) {
            selected = index;
            theme_changed();
        }
        return true;
    }

protected:
    virtual void theme_changed() {}
    explicit view(std::span<const std::string_view> names = defaults)
        : choices(names) {}
    std::size_t theme_index() const { return selected; }
    ~view() = default;

private:
    static constexpr std::string_view defaults[] = {"default"};
    std::span<const std::string_view> choices;
    std::size_t selected = 0;
};
}
