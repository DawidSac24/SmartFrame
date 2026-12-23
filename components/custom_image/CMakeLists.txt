idf_component_register(
    SRCS
        "api/custom_image.cpp"
        "view/custom_image_view.cpp"
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "api/private"
    REQUIRES ui
    PRIV_REQUIRES gfx)
