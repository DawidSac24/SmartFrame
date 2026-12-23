#pragma once

#include <string_view>
#include <cstdint>

namespace ui
{
    template <typename Context>
    class theme
    {
    public:
        virtual std::string_view name() const = 0;
        virtual void draw(Context &context, std::uint32_t) = 0;

        virtual void enter() {}
        virtual void leave() {}
        virtual bool exiting() const { return false; }

    protected:
        ~theme() = default;
    };
}