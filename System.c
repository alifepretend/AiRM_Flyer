#include <stdio.h>
#include "System.h"
#include "Core1.h"
#include "Display.h"
#include "pico/stdlib.h"
#include "Buttons.h"

// A tela a ser desenhada.
Screen screen = NULL;

// O loop que roda continuamente.
Loop loop = NULL;

void System_init() {
    stdio_init_all();

    // Cria o mutex para não dar problema de sincronização entre os cores
    display_init_sync();

    // Inicia o core1 com as tarefas do display, buzzers, etc.
    core1_start();

    // Configura os pinos dos botões
    Buttons_init();
}

void System_loop() {
    Buttons_process();

    if (screen != NULL) {
        screen();
    }

    display_update("MODO MANUAL", "T: 180C  05:00");
    sleep_ms(500);

    #ifndef USE_CORE1
        display_process(); // No Wokwi
    #endif
}