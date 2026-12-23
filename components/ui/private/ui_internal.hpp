#pragma once

#include "scheduler.hpp"
#include "ui.h"

namespace ui
{

    inline constexpr std::size_t max_views = UI_MAX_VIEWS;
    esp_err_t start_controls();
    void process_controls();

    extern scheduler<max_views> view_scheduler;

}