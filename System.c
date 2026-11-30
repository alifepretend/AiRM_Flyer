#include <stdio.h>
#include "System.h"
#include "Core1.h"
#include "Display.h"
#include "pico/stdlib.h"
#include "Buttons.h"
#include "Sensor.h"
#include "hardware/timer.h"
#include "Events.h"
// O loop que roda continuamente.
Loop loop = NULL;

System system = {
    .temp = START_TEMP,
    .stateEvents = &STATE_OFF,
};
static uint64_t last_screen_update = 0;


void System_init() {
    stdio_init_all();

    // Cria o mutex para não dar problema de sincronização entre os cores
    display_init_sync();

    // Inicia o core1 com as tarefas do display, buzzers, etc.
    core1_start();

    // Configura os pinos dos botões
    Buttons_init();

    Sensor_init();
}

void System_loop() {
    static uint64_t t_prev = 0;
uint64_t t_now = time_us_64();
if (t_now - t_prev > 10000ULL) { // avisa se alguma volta passar de 10 ms
    printf("Loop travou por %llu us\n", t_now - t_prev);
}
t_prev = t_now;
    Buttons_process(&system);

    Sensor_process(&system);

    uint64_t current_time = time_us_64();
    if (current_time - last_screen_update >= 50000UL) {
        if (system.stateEvents->drawScreen != NULL) {
            system.stateEvents->drawScreen(&system);
        }
        last_screen_update = current_time;
        #ifndef USE_CORE1
        display_process(); // No Wokwi
    #endif
    }

    

    sleep_ms(1);
}
