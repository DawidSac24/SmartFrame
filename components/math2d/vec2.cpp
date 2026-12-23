#include "vec2.hpp"

#include <cmath>

namespace smartframe::math
{
    float vec2::magnitude() const
    {
        return std::hypot(x, y);
    }

    vec2 vec2::normalized() const
    {
        const float length = magnitude();
        return length == 0.0f ? vec2{} : *this / length;
    }

    vec2 &vec2::normalize()
    {
        *this = normalized();
        return *this;
    }
}
