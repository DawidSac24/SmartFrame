#pragma once

#include "scheduler.hpp"

namespace ui
{

    inline constexpr std::size_t max_views = 16;

    extern scheduler<max_views> view_scheduler;

}