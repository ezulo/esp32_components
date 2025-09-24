#ifndef __DPDT_RELAY_H__
#define __DPDT_RELAY_H__

#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include <esp_err.h>
#include <driver/gpio.h>

#ifdef __cplusplus
extern "C" {
#endif

struct dpdt_relay;
typedef struct dpdt_relay* dpdt_relay_t;

dpdt_relay_t dpdt_relay_init(gpio_num_t relay_pin);

void dpdt_relay_set(dpdt_relay_t relay, bool state);

#ifdef __cplusplus
}
#endif

#endif
