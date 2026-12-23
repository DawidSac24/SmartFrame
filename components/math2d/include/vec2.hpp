#pragma once

namespace smartframe::math
{
    struct vec2
    {
        float x{};
        float y{};

        // Magnitude
        [[nodiscard]] constexpr float magnitude_squared() const { return x * x + y * y; }
        [[nodiscard]] float magnitude() const;

        // Normalization
        [[nodiscard]] vec2 normalized() const;
        vec2 &normalize();

        // Arithmetic
        constexpr vec2 operator+(const vec2 &other) const
        {
            return {x + other.x, y + other.y};
        }

        constexpr vec2 operator-(const vec2 &other) const
        {
            return {x - other.x, y - other.y};
        }

        constexpr vec2 operator*(float scalar) const
        {
            return {x * scalar, y * scalar};
        }

        constexpr vec2 operator/(float scalar) const
        {
            return {x / scalar, y / scalar};
        }

        // Compound arithmetic
        constexpr vec2 &operator+=(const vec2 &other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }

        constexpr vec2 &operator-=(const vec2 &other)
        {
            x -= other.x;
            y -= other.y;
            return *this;
        }

        constexpr vec2 &operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        constexpr vec2 &operator/=(float scalar)
        {
            x /= scalar;
            y /= scalar;
            return *this;
        }
    };
}
