# SmartFrame UI rewrite

## Adding the next view

1. Create a component with a public view header and a .cpp file. Use `components/clock/` as a small example. Set `REQUIRES ui` and `PRIV_REQUIRES gfx`.
2. Derive from `ui::view`. Return a unique static ID from `name()`. Implement `draw(elapsed_ms)`. The UI clears and presents the frame. Use a fixed simulation step for Game of Life and elapsed time for moving particles.
3. For selectable themes, pass a static, nonempty array of literal `std::string_view` names to the base constructor. Read `active_theme()` when drawing. Weather shows this pattern. The default view has a single theme named `default`.
4. Add the dependency in `main/CMakeLists.txt` and a static instance in `main/views.cpp`. Call `ui::register_view(instance, 5000)` before UI startup. Optionally call `ui_enable_view("id")` for boot rotation. The web library lists registered views automatically.
5. Keep drawing on the UI task. The C control functions wait for that task to process requests, so use them from external callers only after startup. View callbacks should return promptly.

## Controls

- `ui add custom_img`, `ui remove weather`, `ui next`
- `ui set weather theme compact`, `ui set spotify theme spinning_disk`
- `ui set spotify exclusive off`, `ui set clock duration 10` (seconds)
- Web settings use GET and POST `/api/screens`. Full saves apply the submitted order. Settings live in RAM. The C API uses milliseconds.
- Default rotation includes Clock and Weather. Spotify takes priority when a cover is available, with a ten-second grace period. Disabling exclusive mode puts available Spotify artwork in the rotation. Custom Image starts disabled.
- The browser crops to 64×64. Direct PNG uploads accept up to 64 KiB, at least 64 pixels on each side and at most 16,384 total pixels. The view center crops to the panel.

## How one image buffer serves every view

Clock, Weather and simple animations draw through `gfx` into the existing HUB75 back buffer. Weather, Spotify and Custom Image borrow the same decoded-image cache. Every image view can borrow it. Avoid adding another full-screen pixel copy to the frame loop.

### A. Choose what to cache

Clock and Weather text use direct drawing. For small fixed Weather icons, keep a sprite or bitmap in flash. For a downloaded background use the cache and overlay current readings through gfx. Procedural animations keep simulation state in their view. The cache holds one reusable image. Every call to ensure uses the view identity and a version identifying the pixels. Change the version for each new file or asset selection.

### B. Create one instance and lend it by reference

In `main/views.cpp`, construct the cache before the views. The image view classes accept a cache reference. Store only this reference in each class. Constructors should only bind dependencies. Defer file access until the UI task draws.

```cpp
namespace {
ui::panel_cache images;
smartframe::weather_view weather{images};
smartframe::spotify_view spotify{images};
smartframe::custom_image_view custom_image{images};
}
```

For example, inside the Spotify class use this constructor and member.

```cpp
public:
    explicit spotify_view(ui::panel_cache &images) : cache(images) {}

private:
    ui::panel_cache &cache;
```

Keep `view::draw(elapsed_ms)` unchanged. The scheduler calls one view at a time. Only the UI task reads or writes the pixel arrays. Workers publish completed files and a generation number through synchronized state. Keep file replacement coordinated with reads. Never put the cache on the 4096-byte UI task stack or define a header-level static copy in each translation unit.

### C. Reload only on a cache miss

In the Spotify draw path, use the generation of the completed album file. This example assumes a single image per view. Include an asset ID in the key if a view switches between several files.

```cpp
const bool ready = cache.ensure(*this, generation, [](auto &rgb, auto &) {
    return gfx_decode_jpeg("/fs/album.jpg", rgb.data(), rgb.size()) == ESP_OK;
});
if (ready)
    gfx_draw_screen(cache.rgb.data());

```

The loader runs only on a cache miss. PNG loading packs transparency into one bit per pixel. Spotify draws overlays onto the panel, preserving the original pixels. Keep the outgoing image valid until its exit animation finishes.

## On-device checks

- [ ] Switch themes and verify GET after saving order, brightness and rotation.
- [ ] Test Spotify pause, cover changes, exclusive interruption and carousel return.
- [ ] Upload, replace and clear a PNG while Weather and Spotify cycle. Verify the next cache miss reloads the right file.
- [ ] Measure stack headroom and the minimum free heap during TLS and PNG decoding.

## Scheduler storage and allocation

Use the existing template in `private/scheduler.hpp`. Keep a registry for all views and an ordered sequence for enabled views. For 16 slots on the ESP32-S3, the pointer, duration and availability entries take about 192 bytes. The rotation adds 16 bytes plus counters. Resolve names when handling commands. Draw directly through the current index.

```cpp
std::array<entry, Capacity> entries{};
std::array<std::uint8_t, Capacity> rotation{};
```

- **Default** — static scheduler and views. No allocator. Guard the index range if changing capacity. Keep the existing registry count separate from active count and cursor.
- **If name searches become expensive** — add a fixed open-addressed index mapping names to registry slots. Compare full names on collisions. Borrow immutable names from static views. Keep rotation independent.
- **Existing C hash map** — for startup-only registration, pre-size it and use an aligned, dedicated arena lasting as long as the map. Budget for copied keys, padding and the map header. The arena cannot reclaim old tables on growth. Avoid removal and reinsertion for enable/disable. For repeated dynamic registration use a general allocator that supports individual frees.
- **Other resources** — use a pool only for many equal-sized objects with independent lifetimes. Use RAII with the matching deleter for owned temporary decoder output.

## Conventions and verification

Use `ui::view`, `ui::scheduler`, `clock_view`, `draw_analog()`, `duration_ms` and `now_us`. Prefix exported C functions with `ui_`. Keep C++ types in `.hpp` and C-callable functions in guarded `.h` files.

After each milestone run `idf.py build size size-components`. Record free internal heap, largest DMA block, minimum heap and UI stack high-water mark with the same workload. Compare the completed rewrite to the previous full firmware. The temporary headless build omits display and image costs.
