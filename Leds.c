#include "Leds.h"
#include "pico/mutex.h"
#include "pico/stdlib.h"
#include <stdbool.h>

typedef enum {
    LED_OFF = 0,
    LED_ON,
    LED_BLINK
} LedMode;

typedef struct {
    LedMode mode;
    uint32_t half_period_ms; // para piscar, metade do período total
} LedState;

static const uint LED_PINS[LED_COUNT] = {
    PIN_LED_STATUS,
    PIN_LED_HEATER
};

// variáveis compartilhadas entre cores
static mutex_t leds_mutex;
static LedState req_state[LED_COUNT];
static volatile bool req_dirty[LED_COUNT] = {false, false};

// para controlar no core 1
static LedState active_state[LED_COUNT];
static bool pin_level[LED_COUNT] = {false, false};
static uint32_t last_toggle_ms[LED_COUNT] = {0, 0};

void leds_init_sync(void) {
    mutex_init(&leds_mutex);
}

void leds_init(void) {
    for (int i = 0; i < LED_COUNT; i++) {
        gpio_init(LED_PINS[i]);
        gpio_set_dir(LED_PINS[i], GPIO_OUT);
        gpio_put(LED_PINS[i], 0); // inicialmente desligado
    
        active_state[i].mode = LED_OFF;
        active_state[i].half_period_ms = 0;
        pin_level[i] = false;
        last_toggle_ms[i] = 0;
    }
}

static void set_led_request(LedId id, LedMode mode, uint32_t period_ms) {
    if (id>= LED_COUNT) return;

    uint32_t half = period_ms / 2;
    if (mode == LED_BLINK && half < 10) {
        half = 10; // limite inferior para piscar
    }

    mutex_enter_blocking(&leds_mutex);
    req_state[id].mode = mode;
    req_state[id].half_period_ms = half;
    req_dirty[id] = true;
    mutex_exit(&leds_mutex);
}

void leds_on(LedId id) {
    set_led_request(id, LED_ON, 0);
}

void leds_off(LedId id) {
    set_led_request(id, LED_OFF, 0);
}

void leds_blink(LedId id, uint32_t period_ms) {
    set_led_request(id, LED_BLINK, period_ms);
}

void leds_all_off(void) {
    for (int i = 0; i < LED_COUNT; i++) {
        leds_off((LedId)i);
    }
}

void leds_process(void) {
    uint32_t now_ms = to_ms_since_boot(get_absolute_time());

    for(int i = 0; i < LED_COUNT; i++) {
        // verifica se há requisição pendente
        if (req_dirty[i]) {
            mutex_enter_blocking(&leds_mutex);
            active_state[i] = req_state[i];
            req_dirty[i] = false;
            mutex_exit(&leds_mutex);

            if (active_state[i].mode == LED_OFF) {
                pin_level[i] = false;
                gpio_put(LED_PINS[i], 0);
            } else {
                pin_level[i] = true;
                gpio_put(LED_PINS[i], 1);
                last_toggle_ms[i] = now_ms;
            }
        }

        if (active_state[i].mode == LED_BLINK) {
            if (now_ms - last_toggle_ms[i] >= active_state[i].half_period_ms) {
                pin_level[i] = !pin_level[i];
                gpio_put(LED_PINS[i], pin_level[i]);
                last_toggle_ms[i] = now_ms;
            }
        }
    }
}