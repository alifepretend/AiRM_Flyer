#pragma once
#include <stdbool.h>
#include <stdint.h>

// Mapeamento dos pinos (all in with pull up)
#define PIN_BTN_ON_OFF          6
#define PIN_BTN_TEMP_PLUS       7
#define PIN_BTN_TEMP_MINUS      8
#define PIN_BTN_TIME_PLUS       9
#define PIN_BTN_TIME_MINUS      10
#define PIN_BTN_RECIPES         11
#define PIN_DOOR_SENSOR         12

typedef struct {
    void (*cb_on_off_btn)(void);
    void (*cb_start_pause_btn)(void);
    void (*cb_plus_temp_btn)(void);
    void (*cb_minus_temp_btn)(void);
    void (*cb_plus_time_btn)(void);
    void (*cb_minus_time_btn)(void);
    void (*cb_recipes_btn)(void);
    void (*cb_door_open)(void);
    void (*cb_door_close)(void);
}ButtonsCallbacks;

void btn_input_init(const ButtonsCallbacks *callbacks);
void btn_input_process(bool is_system_on);
bool btn_input_is_door_open(void);