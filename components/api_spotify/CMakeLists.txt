idf_component_register(
    SRCS
        "api/sp_auth.c"
        "api/sp_client.c"
        "api/sp_cmd.c"
        "api/sp_manager.c"
        "api/sp_parse.c"
        "api/sp_state.c"
        "api/sp_storage.c"
        "api/sp_task.c"
        "view/spotify_view.cpp"
        "view/themes/default.cpp"
        "view/themes/square.cpp"
        "view/themes/disk.cpp"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "api/private" "view/private"
    REQUIRES ui
    PRIV_REQUIRES gfx wifi config storage http_client mbedtls cjson console esp_timer)
