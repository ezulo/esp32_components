set (req driver freertos)

idf_component_register(
    SRCS "linear_actuator.c"
    INCLUDE_DIRS .
    REQUIRES ${req}
)
