#pragma once

#include "ui.h"
#include "view.hpp"

#include <cstdint>

namespace ui
{

    esp_err_t register_view(view &item,
                            std::uint32_t duration_ms);

}