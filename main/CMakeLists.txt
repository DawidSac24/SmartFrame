idf_component_register(SRCS "main.c" "views.cpp"
                       INCLUDE_DIRS "."
                       PRIV_REQUIRES clock rain custom_image ui wifi web_server api_weather api_spotify cli config storage esp_event http_client)