idf_component_register(SRCS "main.c" "hw.c" "game.c" "gfx.c" "text.c" INCLUDE_DIRS "."
                       REQUIRES esp_driver_i2c esp_driver_gpio esp_driver_rmt esp_driver_i2s esp_timer app_update esp_partition nvs_flash)
target_compile_options(${COMPONENT_LIB} PRIVATE -O2 -Wno-misleading-indentation -Wno-parentheses -Wno-format-truncation -Wno-missing-field-initializers -Wno-unused-function -Wno-unused-const-variable)
