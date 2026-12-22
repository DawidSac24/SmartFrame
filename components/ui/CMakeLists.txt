idf_component_register(
    SRCS
        "ui_api.cpp"
        "ui.cpp"
        "ui_task.cpp"

    INCLUDE_DIRS
        "include"

    PRIV_INCLUDE_DIRS
        "private"

    PRIV_REQUIRES
        gfx
        esp_timer
)