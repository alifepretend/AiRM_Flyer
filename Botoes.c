#include "Botoes.h"
#include "pico/stdlib.h"
#include <string.h>

#define DEBOUNCE_TIME_MS 40
#define HOLD_ON_MS 2000
#define HOLD_OFF_MS 2000

// cada entrada digital com debounce terá esse estado interno
typedef struct {
    uint pin;
    bool stable_state;  //solto = HIGH (true), pressionado = LOW (false)
    bool last_raw;
    uint32_t last_change_ms;
} DebouncedPin;

static ButtonsCallbacks cbs;

// acredito que vai facilitar com nomes, os botões com nomes, e não com números de pinos
enum {IDX_TEMP_P = 0, IDX_TEMP_M, IDX_TIME_P, IDX_TIME_M, IDX_RECIPES, NUM_BUTTONS};

// arrumando cada botão com a sua estrutura
static DebouncedPin simple_buttons[NUM_BUTTONS] = {
    {PIN_BTN_TEMP_PLUS, true, true, 0},
    {PIN_BTN_TEMP_MINUS, true, true, 0},
    {PIN_BTN_TIME_PLUS, true, true, 0},
    {PIN_BTN_TIME_MINUS, true, true, 0},
    {PIN_BTN_RECIPES, true, true, 0}
};

static DebouncedPin power_button = {PIN_BTN_ON_OFF, true, true, 0};
static DebouncedPin door_sensor = {PIN_DOOR_SENSOR, true, true, 0};

// para controlar o tempo do botão de ligar e desligar
static uint32_t power_press_start_ms = 0;
static bool power_hold_triggered = false;

static void init_pin_pullup(DebouncedPin *p) {
    gpio_init(p->pin);
    gpio_set_dir(p->pin, GPIO_IN);
    gpio_pull_up(p->pin);
    p->stable_state = gpio_get(p->pin);
    p->last_raw = p->stable_state;
    p->last_change_ms = 0;
}

// função para retornar true se o estado estável mudou após o tempo de debounce
static bool update_debounced(DebouncedPin *p, uint32_t now_ms) {
    bool raw = gpio_get(p->pin);
    if (raw != p->last_raw) {
        p->last_change_ms = now_ms;
        p->last_raw = raw;
    } 
    if ((now_ms - p->last_change_ms) >= DEBOUNCE_TIME_MS && raw != p->stable_state) {
        p->stable_state = raw;
        return true;  // estado estável mudou
    }
    return false;  // estado estável não mudou
}

void button_input_init(const ButtonsCallbacks *callbacks) {
    if (callbacks ) {
        memcpy(&cbs, callbacks, sizeof(ButtonsCallbacks));
    } else {
        memset(&cbs, 0, sizeof(ButtonsCallbacks));
    }

    init_pin_pullup(&power_button);
    init_pin_pullup(&door_sensor);
    for (int i = 0; i < NUM_BUTTONS; i++) {
        init_pin_pullup(&simple_buttons[i]);
    }
}

void btn_input_process(bool is_system_on) {
    uint32_t now_ms = to_ms_since_boot(get_absolute_time());

    // Processa o botão de ligar/desligar
    if (update_debounced(&power_button, now_ms)) {
        if (!power_button.stable_state) {  // botão pressionado
            power_press_start_ms = now_ms;
            power_hold_triggered = false;
        } else {  // botão solto
            if (!power_hold_triggered && cbs.cb_on_off_btn) {
                cbs.cb_on_off_btn();
            }
        }
    }

    // Verifica se o botão de ligar/desligar está sendo mantido pressionado
    if (!power_button.stable_state && !power_hold_triggered) {
        uint32_t hold_limit = is_system_on ? HOLD_OFF_MS : HOLD_ON_MS;
        if ((now_ms - power_press_start_ms) >= hold_limit) {
            power_hold_triggered = true;
            if (cbs.cb_on_off_btn) {
                cbs.cb_on_off_btn();  // Chama a função de callback para ligar/desligar
            }
        }
    }

    // botoes simples que disparam na borda de descida
    void (*simple_cbs[NUM_BUTTONS])(void) = {
        cbs.cb_plus_temp_btn,
        cbs.cb_minus_temp_btn,
        cbs.cb_plus_time_btn,
        cbs.cb_minus_time_btn,
        cbs.cb_recipes_btn
    };

    for (int i = 0; i < NUM_BUTTONS; i++) {
        if (update_debounced(&simple_buttons[i], now_ms) && !simple_buttons[i].stable_state) {  // botão pressionado
            if (simple_cbs[i]) {
                simple_cbs[i]();
            }
        }
    }

    // para o sensor da porta, não lembro agora a lógica certinho 
    // vou assumir LOW = fechada e HIGH aberta
    if (update_debounced(&door_sensor, now_ms)) {
        if (!door_sensor.stable_state) {  // porta fechada
            if (cbs.cb_door_close) {
                cbs.cb_door_close();
            }
        } else {  // porta aberta
            if (cbs.cb_door_open) {
                cbs.cb_door_open();
            }
        }
    }
}

bool btn_input_is_door_open(void) {
    return door_sensor.stable_state;  // HIGH = aberta, LOW = fechada
}

