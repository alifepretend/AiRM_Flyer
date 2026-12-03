#include <stdio.h>
#include "pico/stdlib.h"
#include "Core1.h"
#include "Display.h"
#include "Buzzer.h"
#include "Leds.h"

//#define USE_CORE1

int main() {
    stdio_init_all();

    // Cria o mutex para não dar problema de sincronização entre os cores
    display_init_sync();
    buzzer_init_sync();
    leds_init_sync();
    core1_start();

    system_init();

    while (true) {
        system_process();
        sleep_ms(500);

    #ifndef USE_CORE1
        display_process(); // No Wokwi
        buzzer_process(); // No Wokwi
        leds_process(); // No Wokwi
    #endif

    sleep_ms(5); // descansar pq ninguém é de ferro
    }
}
