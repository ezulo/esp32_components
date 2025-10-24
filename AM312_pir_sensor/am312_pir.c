#include "am312_pir.h"

#define HIGH    1
#define LOW     0

struct am312_pir_sensor { 
    gpio_num_t out_pin;
};

am312_pir_sensor_t am312_pir_sensor_init(gpio_num_t out_pin) {
    esp_err_t reset_res = gpio_reset_pin(out_pin);
    esp_err_t dir_res = gpio_set_direction(out_pin, GPIO_MODE_INPUT);
    if (reset_res != ESP_OK || dir_res != ESP_OK) return NULL;
    am312_pir_sensor_t device = malloc(sizeof(struct am312_pir_sensor));
    device->out_pin = out_pin;
    return device;
}

bool am312_pir_sensor_detect(am312_pir_sensor_t device) {
    return gpio_get_level(device->out_pin);
}

