#include "Sensor.h"
#include "Misc.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/adc.h"

#define ADC_CHANNEL     0
#define SENSOR_DT_CHECK 5000ULL // 5 ms
#define ADC_SAMPLES     20      // 20 * 5 ms = 100 ms (rejeita ruído de 60 Hz)
#define DOOR_N_CHECK    10      // 10 * 5 ms = 50 ms de debounce

static uint32_t adc_acc = 0;
static uint8_t  adc_count = 0;
static float    current_temp = 0.0f;

static uint8_t  door_counter = 0;
static uint64_t last_sensor_check = 0;
static bool     door_open_valid_state = false;

static float raw_to_temp(float raw_val) {
    // TO-DO: Calibrar certinho.
    return raw_val * (200.0f / 4095.0f) + 20.0f;
}

void Sensor_init(System* system) {
    // Configura GPIO do sensor da porta.
    gpio_init(DOOR_SENSOR);
    gpio_set_dir(DOOR_SENSOR, GPIO_IN);
    gpio_pull_up(DOOR_SENSOR);
    door_open_valid_state = gpio_get(DOOR_SENSOR);

    // Configura o ADC0 para o GPIO do sensor de temperatura.
    adc_init();
    adc_gpio_init(TEMP_SENSOR);
    adc_select_input(ADC_CHANNEL);
    current_temp = raw_to_temp((float)adc_read());
    system->is_door_open = gpio_get(DOOR_SENSOR);
}

void Sensor_process(System* system) {
    uint64_t current_time = time_us_64();
    if (current_time - last_sensor_check < SENSOR_DT_CHECK) {
        return;
    }
    last_sensor_check = current_time;

    // 1. Média em blocos do ADC
    adc_acc += adc_read();
    if (++adc_count >= ADC_SAMPLES) {
        float avg_raw = (float)adc_acc / ADC_SAMPLES;
        current_temp = raw_to_temp(avg_raw);
        adc_acc = 0;
        adc_count = 0;
    }

    // 2. Debounce do sensor da porta
    bool raw_val = gpio_get(DOOR_SENSOR);
    if (raw_val == door_open_valid_state) {
        door_counter = 0;
        return;
    }

    if (++door_counter >= DOOR_N_CHECK) {
        door_open_valid_state = raw_val;
        system->is_door_open = door_open_valid_state;
        door_counter = 0;

        if (system->is_door_open) {
            Debug_printf("Door opened!");
            if (system->stateEvents->onDoorOpen) system->stateEvents->onDoorOpen(system);
        } else {
            if (system->stateEvents->onDoorClose) system->stateEvents->onDoorClose(system);
        }
    }
}

float Sensor_getTemperature(void) {
    return current_temp;
}

// bool Sensor_isDoorOpen(void) {
//     return door_open_valid_state;
// }