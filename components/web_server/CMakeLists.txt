# UI migration: restore api_screens.c and its ui and cjson dependencies together.
idf_component_register(SRCS  "web_server.c" "root.c" "spotify.c" "api_upload.c" "api_custom_img.c"
                       INCLUDE_DIRS "include"
                       REQUIRES config esp_https_server esp_wifi esp_netif api_spotify
                       EMBED_TXTFILES "../../web_assets/index.html" "certs/cacert.pem" "certs/prvtkey.pem")