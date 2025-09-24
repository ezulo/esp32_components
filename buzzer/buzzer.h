#ifndef __BUZZER_H__
#define __BUZZER_H__

#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <driver/gpio.h>
#include <esp_err.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define BUZZ_SHORT 0
#define BUZZ_LONG  1

struct buzzer;
typedef struct buzzer* buzzer_t;

buzzer_t buzzer_init(gpio_num_t buzzer_pin);

esp_err_t buzzer_listen(buzzer_t device, QueueHandle_t event_queue);

#ifdef __cplusplus
}
#endif

#endif

