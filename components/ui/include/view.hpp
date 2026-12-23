#pragma once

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

    auto themes() const { return choices; }
    auto active_theme() const { return selected; }

    bool set_theme(std::string_view name)
    {
        auto it = std::find(choices.begin(), choices.end(), name);
        if (it == choices.end())
            return false;
        selected = *it;
        return true;
    }

protected:
    explicit view(std::span<const std::string_view> names = defaults)
        : choices(names), selected(names.front()) {}
    ~view() = default;

private:
    static constexpr std::string_view defaults[] = {"default"};
    std::span<const std::string_view> choices;
    std::string_view selected;
};
}
