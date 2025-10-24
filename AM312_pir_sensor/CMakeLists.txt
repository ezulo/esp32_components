set (req driver freertos)

idf_component_register(
    SRCS "am312_pir.c"
    INCLUDE_DIRS .
    REQUIRES ${req}
)
