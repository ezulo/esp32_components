#ifndef __LINEAR_ACTUATOR_H__
#define __LINEAR_ACTUATOR_H__

#include <stdio.h>
#include <driver/gpio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct linear_actuator;
typedef struct linear_actuator* linear_actuator_t;

linear_actuator_t linear_actuator_init(gpio_num_t power_pin, gpio_num_t polarity_pin);

esp_err_t linear_actuator_power(linear_actuator_t device, bool power);

esp_err_t linear_actuator_polarity(linear_actuator_t device, bool polarity);

#ifdef __cplusplus
}
#endif

#endif
