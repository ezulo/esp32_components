set (req driver freertos)

idf_component_register(
    SRCS "dpdt_relay.c"
    INCLUDE_DIRS .
    REQUIRES ${req}
)
