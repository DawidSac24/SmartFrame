idf_component_register(
     SRCS
          "simulation/rain_simulation.cpp"
          "view/rain_view.cpp"
          "view/themes/classic.cpp"
     INCLUDE_DIRS "include"
     PRIV_INCLUDE_DIRS "view" "simulation"
     REQUIRES ui math2d
     PRIV_REQUIRES gfx esp_hw_support)
