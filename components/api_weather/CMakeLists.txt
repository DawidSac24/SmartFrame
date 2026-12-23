idf_component_register(SRCS "weather_view.cpp" "wea_manager.c" "wea_state.c" "wea_task.c" "wea_parse.c" "wea_cmd.c" "wea_client.c"
                       INCLUDE_DIRS "include"
                       PRIV_INCLUDE_DIRS "."
                       REQUIRES ui
                       PRIV_REQUIRES gfx wifi config esp_http_client mbedtls cjson console lodepng http_client)