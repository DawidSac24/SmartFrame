idf_component_register(
    SRCS
        "ui_api.cpp"
        "image_cache.cpp"
        "ui.cpp"
        "ui_task.cpp"

    INCLUDE_DIRS
        "include"

    PRIV_INCLUDE_DIRS
        "private"

    REQUIRES esp_timer
    PRIV_REQUIRES
        lodepng
        gfx
)