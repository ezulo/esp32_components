#include "buzzer.h"

#define BUZZ_DELAY CONFIG_BUZZER_HIGH_DELAY // How long a short buzz is
#define BUZZ_LISTENER_TIMEOUT_MS 1000      // Timeout for buzz event polling
#define BUZZ_LONG_MULT 10                  // Multiplier for BUZZ_LONG event

struct buzzer {
    gpio_num_t buzzer_pin;
};

static void buzzer_pulse(buzzer_t device, uint8_t buzz_option) {
    uint32_t buzz_length = BUZZ_DELAY / portTICK_PERIOD_MS;
    uint8_t  buzz_n = 1;
    switch (buzz_option) {
        case BUZZ_SHORT:
            break;
        case BUZZ_LONG:
            buzz_n = 3;
            buzz_length = buzz_length * BUZZ_LONG_MULT;
            break;
        default:
            return;
    }
    for (int i = 0; i < buzz_n; i++) {
        gpio_set_level(device->buzzer_pin, 1);
        vTaskDelay(buzz_length);
        gpio_set_level(device->buzzer_pin, 0);   
        vTaskDelay(buzz_length);
    }
}

buzzer_t buzzer_init(gpio_num_t buzzer_pin) {
    esp_err_t reset_res = gpio_reset_pin(buzzer_pin);
    if (reset_res != ESP_OK) {
        return NULL;
    }
    esp_err_t dir_res = gpio_set_direction(buzzer_pin, GPIO_MODE_OUTPUT);
    if (dir_res != ESP_OK) {
        return NULL;
    }
    buzzer_t device = malloc(sizeof(struct buzzer));
    device->buzzer_pin = buzzer_pin;
    return device;
}

esp_err_t buzzer_listen(buzzer_t device, QueueHandle_t event_queue) {
    if (device == NULL || event_queue == NULL) {
        return ESP_ERR_INVALID_STATE;
    }
    uint8_t res;
    while (1) {
        if (xQueueReceive(event_queue, &res, 1000) == pdPASS) {
            buzzer_pulse(device, res);
        }
    }
    return ESP_OK; // should never return
}

