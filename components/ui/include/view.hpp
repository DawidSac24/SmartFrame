#pragma once

#include <cstdint>
#include <span>
#include <string_view>

namespace ui {

class view {
public:
  virtual std::string_view name() const = 0;

  virtual void draw(std::uint32_t elapsed_ms) = 0;
  
  virtual void enter() {}
  virtual void leave() {}

  virtual std::span<const std::string_view> themes() const { return {}; }

  virtual std::string_view active_theme() const { return {}; }

  virtual bool set_theme(std::string_view name) { return false; }

protected:
  ~view() = default;
};

} // namespace ui
