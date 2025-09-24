#include "linear_actuator.h"

#define HIGH    1
#define LOW     0

struct linear_actuator {
    gpio_num_t power;
    gpio_num_t polarity;
};

linear_actuator_t linear_actuator_init(gpio_num_t power_pin, gpio_num_t polarity_pin) {
    esp_err_t res;
    res = gpio_reset_pin(power_pin);
    if (res != ESP_OK) {
        return NULL;
    }
    res = gpio_reset_pin(polarity_pin);
    if (res != ESP_OK) {
        return NULL;
    }
    res = gpio_set_direction(power_pin, GPIO_MODE_OUTPUT);
    if (res != ESP_OK) {
        return NULL;
    }
    res = gpio_set_direction(polarity_pin, GPIO_MODE_OUTPUT);
    if (res != ESP_OK) {
        return NULL;
    }
    linear_actuator_t act = malloc(sizeof(struct linear_actuator));
    act->power = power_pin;
    act->polarity = polarity_pin;
    return act;
}

esp_err_t linear_actuator_power(linear_actuator_t device, bool power) {
    if (power) {
        gpio_set_level(device->power, HIGH);
    } else {
        gpio_set_level(device->power, LOW);
    }
    return ESP_OK;
}

esp_err_t linear_actuator_polarity(linear_actuator_t device, bool polarity) {
    if (polarity) {
        gpio_set_level(device->polarity, HIGH);
    } else {
        gpio_set_level(device->polarity, LOW);
    }
    return ESP_OK;
}
