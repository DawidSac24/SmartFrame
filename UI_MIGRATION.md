# SmartFrame UI rewrite

**Next milestone — verify the round Clock on the panel, then add Weather to exercise rotation.** The firmware builds with Clock enabled. Hardware verification is pending.

## 1. Follow a frame

- [x] `main/views.cpp` registers one static Clock for 5000 ms and enables it before `main/main.c` starts the task. The scheduler instance lives in `components/ui/ui.cpp`.
- [x] `components/ui/ui_task.cpp` measures monotonic elapsed milliseconds, advances the scheduler, clears the HUB75 back buffer, draws, presents and yields.
- [x] `components/ui/private/scheduler.tpp` times each active slot. Priority and a single active view pause rotation. Zero duration means manual advance. Manual next and removal of the current view reset its timer. A long frame advances once so the new view gets its full duration.
- [x] `components/clock/clock_view.cpp` reads local wall time independently of frame timing. Fixed tick marks live in flash. Hands draw directly through gfx. The clock uses no decoded image storage.
- [ ] Verify the panel shows `--:--` before time sync, then local time with a red second hand. Check midnight, time zone and stack headroom.
- [ ] Port remaining themes from `components/screens/clock_themes.c` when needed. Preserve default, default_small, date_center, date_left, split, round, round_num, square and square_num. Keep round as the startup theme.

## 2. Migration boundaries

Legacy `components/screens/CMakeLists.txt` excludes old sources. UI CLI commands and the web screen route are offline. Keep runtime commands on the UI task once other clients are connected. The current direct wrappers are for startup.

## 3. Rotate Clock and Weather

- [ ] Use the two existing arrays in `components/ui/private/scheduler.hpp`. Verify timed rotation with both views enabled. Register once, reject duplicate IDs and overflow, and enable separately. Keep registered slots stable for the firmware lifetime.
- [ ] Append an index on enable. Ignore repeat enables. On disable, shift later indices left and adjust the cursor so the next view is never skipped. Handle empty rotation and removing the active view. Call enter and leave once per actual change.
- [ ] Add `components/api_weather/weather_view.cpp` and `include/weather_view.hpp`. Update the component build and register in `main/views.cpp`. Port the two Weather themes. Read a synchronized snapshot and handle startup before the first forecast.
- [ ] Verify 5 seconds each, next, disable, re-enable at the tail and an empty carousel.

## 4. Restore controls

- [ ] Implement remaining declarations from `components/ui/include/ui.h` in `ui_api.cpp` and add a snapshot API. Replace direct runtime calls with queued commands. Only the UI task changes the scheduler after startup.
- [ ] Use a bounded FreeRTOS queue of copied commands. Resolve stable IDs or copy strings before request buffers expire. Handle queue-full errors. Validate a whole web update before applying it.
- [ ] Port the old CLI commands to the API. Restore GET and POST in `components/web_server/api_screens.c`. List themes from views, use synchronized snapshots, preserve JSON fields and remove the old eight-screen limit.
- [ ] Restore `api_screens.c`, `ui` and `cjson` in the web build and uncomment the include and handler in `web_server.c`. Test saving and reloading settings in the browser.

## 5. Add images and priority

- [ ] Instantiate one `ui::panel_cache` in `main/views.cpp` when adding the first decoded image. The header-only helper is ready in `components/ui/include/image_cache.hpp`.
- [ ] Port Spotify into `components/api_spotify/`. Keep its 10-second availability grace period in the feature. Use a separate priority index so playback can interrupt and resume the carousel. Verify exclusive mode and disabling during playback.
- [ ] Port Custom Image into `components/custom_image/`. Keep ID `custom_img` and start disabled. Bound PNG decode memory, preserve cropping and alpha handling, and test an upload during playback. Measure temporary decode allocations.
- [ ] Port Game of Life when ready. Two 64×64 bitmaps take 1 KiB. Remove legacy sources after checking all callers.

## How one image buffer serves every view

Clock, Weather and simple animations draw through `gfx` into the existing HUB75 back buffer. Allocate the shared decoded-image cache when porting the first image feature. Every image view can borrow it. Avoid adding another full-screen pixel copy to the frame loop.

### A. Choose what to cache

Clock and Weather text use direct drawing. For small fixed Weather icons, keep a sprite or bitmap in flash. For a downloaded background use the cache and overlay current readings through gfx. Procedural animations keep simulation state in their view. The cache holds one reusable image. Every call to ensure uses the view identity and a version identifying the pixels. Change the version for each new file or asset selection.

### B. Create one instance and lend it by reference

In `main/views.cpp`, construct the cache before the views. The following wiring assumes the future image view classes accept a cache reference. Store only this reference in each class. Constructors should only bind dependencies. Defer file access until the UI task draws.

```cpp
namespace {
ui::panel_cache images;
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

- [ ] Validate that the decoded image fills 64×64 pixels before marking it valid. Draw a fallback on failure and retry on new data or with a delay. Keep theme overlays out of cached source pixels.
- [ ] For Custom Image, convert the temporary RGBA result to RGB and set mask bit `i % 8` in byte `i / 8` when alpha exceeds 128. Clear the mask before conversion. Free temporary decoder memory on every exit. Draw opaque pixels only. The RGB bulk draw function ignores the mask.
- [ ] Exercise Spotify → Clock → Spotify. Clock leaves the cache alone, so the second Spotify draw reuses the same pixels. Exercise Spotify → Custom Image → Spotify. Spotify must decode again even if its own track state says decoded.
- [ ] Finish outgoing animations before handing the cache to another image view. A crossfade requiring two simultaneous decoded sources exceeds this single-cache design.
- [ ] Remove the original per-feature pixel caches when porting them. Verify one owner in the linker map. RGB uses 12,288 bytes and the mask uses 512 bytes, plus metadata. Compared with 28 KiB previously retained when both caches were populated, the pixel storage saves 15.5 KiB. Measure decoder peaks separately.

## Scheduler storage and allocation

Use the existing template in `private/scheduler.hpp`. Keep a registry for all views and an ordered sequence for enabled views. For 16 slots on the ESP32-S3, the current pointer and duration entries take 128 bytes. The rotation adds 16 bytes plus counters. Resolve names when handling commands. Draw directly through the current index.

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
