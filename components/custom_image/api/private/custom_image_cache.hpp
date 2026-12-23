#pragma once

#include "image_cache.hpp"

namespace smartframe::custom_image {
bool ensure_cached(const ui::view &owner, ui::panel_cache &cache);
}
