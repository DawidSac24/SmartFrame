idf_component_register(SRCS "clock_view.cpp"
                            "themes/digital.cpp"
                            "themes/analog.cpp"
                            "themes/round.cpp"
                            "themes/square.cpp"
                       INCLUDE_DIRS "include"
                       PRIV_INCLUDE_DIRS "private"
                       REQUIRES ui
                       PRIV_REQUIRES gfx)
