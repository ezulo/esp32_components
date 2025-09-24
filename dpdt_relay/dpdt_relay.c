#include "dpdt_relay.h"

#define HIGH 1
#define LOW 0

struct dpdt_relay {
    gpio_num_t relay_pin;
};

dpdt_relay_t dpdt_relay_init(gpio_num_t relay_pin) {
    esp_err_t reset_res = gpio_reset_pin(relay_pin);
    if (reset_res != ESP_OK) {
        return NULL;
    }
    esp_err_t dir_res = gpio_set_direction(relay_pin, GPIO_MODE_OUTPUT);
    if (dir_res != ESP_OK) {
        return NULL;
    }
    dpdt_relay_t relay = malloc(sizeof(struct dpdt_relay));
    relay->relay_pin = relay_pin;
    return relay;
}

void dpdt_relay_set(dpdt_relay_t device, bool state) {
    if (state) {
        gpio_set_level(device->relay_pin, HIGH);
    } else {
        gpio_set_level(device->relay_pin, LOW);
    }
}

