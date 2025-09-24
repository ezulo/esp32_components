#include <stdio.h>
#include <stdlib.h>
#include <iot_servo.h>
#include "sg90_servo.h"

#define SERVO_CHANNEL       0
#define SERVO_ANGLE_LOW     atof(CONFIG_SERVO_ANGLE_ALARM_LOW)
#define SERVO_ANGLE_HIGH    atof(CONFIG_SERVO_ANGLE_ALARM_HIGH)
#define SERVO_ANGLE_MAX     atof(CONFIG_SERVO_ANGLE_MAX)

#define SERVO_MODE          LEDC_LOW_SPEED_MODE

/* This isn't currently used in a practical way; simply enforces calling sg90_servo_init first */
struct sg90_servo {
    int angle_low;
    int angle_high;
    int servo_channel;
    bool active;
};

sg90_servo_t sg90_servo_init(gpio_num_t signal_pin) {
    sg90_servo_t ret = malloc(sizeof(struct sg90_servo));
    gpio_reset_pin(signal_pin);
    // servo_cfg with some working defaults
    servo_config_t servo_cfg = {
        .max_angle = SERVO_ANGLE_MAX,
        .min_width_us = 500,
        .max_width_us = 2500,
        .freq = 50,
        .timer_number = LEDC_TIMER_0,
        .channels = {
            .servo_pin = { signal_pin },
            .ch = { LEDC_CHANNEL_0 }
        },
        .channel_number = 1
    };
    iot_servo_init(SERVO_MODE, &servo_cfg);
    ret->angle_low = SERVO_ANGLE_LOW;
    ret->angle_high = SERVO_ANGLE_HIGH;
    ret->servo_channel = SERVO_CHANNEL;
    ret->active = true;
    if (sg90_servo_low(ret) == ESP_OK) {
        return ret;
    }
    return NULL;
}

esp_err_t sg90_servo_high(sg90_servo_t device) {
    if (device == NULL || !device->active) return ESP_ERR_INVALID_STATE;
    iot_servo_write_angle(SERVO_MODE, device->servo_channel, device->angle_high);
    return ESP_OK;
}

esp_err_t sg90_servo_low(sg90_servo_t device) {
    if (device == NULL || !device->active) return ESP_ERR_INVALID_STATE;
    iot_servo_write_angle(SERVO_MODE, device->servo_channel, device->angle_low);
    return ESP_OK;
}

//do we need this even
//esp_err_t sg90_servo_free(sg90_servo_t device) {
//    if (device == NULL || !device->active) return ESP_ERR_INVALID_STATE;
//    esp_err_t deinit_res = iot_servo_deinit(LEDC_LOW_SPEED_MODE);
//    if (deinit_res != ESP_OK) return deinit_res;
//    device->active = false;
//    return ESP_OK;
//}
