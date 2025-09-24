set (req driver freertos esp_idf_lib_helpers)

idf_component_register(
    SRCS buzzer.c
    INCLUDE_DIRS .
    REQUIRES ${req}
)
