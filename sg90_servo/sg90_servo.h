#ifndef __SG90_SERVO_H__
#define __SG90_SERVO_H__

#include <freertos/FreeRTOS.h>
#include <esp_err.h>
#include <iot_servo.h>
#include <driver/gpio.h>

struct sg90_servo;
typedef struct sg90_servo* sg90_servo_t;

sg90_servo_t servo_init(gpio_num_t signal_pin);

esp_err_t sg90_servo_high(sg90_servo_t device);

esp_err_t sg90_servo_low(sg90_servo_t device);

/* Do we need this? */
//esp_err_t sg90_servo_free(sg90_servo_t device);

#endif
