idf_component_register(
    SRCS
        "api/wea_client.c"
        "api/wea_cmd.c"
        "api/wea_manager.c"
        "api/wea_parse.c"
        "api/wea_state.c"
        "api/wea_task.c"
        "view/weather_view.cpp"
        "view/themes/default.cpp"
        "view/themes/compact.cpp"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "api/private" "view/private"
    REQUIRES ui
    PRIV_REQUIRES gfx wifi config esp_http_client mbedtls cjson console lodepng http_client)
