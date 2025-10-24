#ifndef __AM312_PIR_H__
#define __AM312_PIR_H__

#include "driver/gpio.h"

struct am312_pir_sensor;
typedef struct am312_pir_sensor* am312_pir_sensor_t;

am312_pir_sensor_t am312_pir_sensor_init(gpio_num_t out_pin);

bool am312_pir_sensor_detect(am312_pir_sensor_t device);

#endif
