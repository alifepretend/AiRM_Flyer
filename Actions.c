#include "Actions.h"
#include "Events.h"
#include <stdbool.h>
#include "hardware/timer.h"
#include <stdio.h>

// ------------------------------------------------
// STATE OFF
// ------------------------------------------------

// Inicia do zero o sistema na tela de configuração.
void action_turn_on(System* system) {
    system->stateEvents = &STATE_MAIN_MENU;
    printf("Turned on!");
}

// ------------------------------------------------
// STATE MAIN_MENU
// ------------------------------------------------

// Desliga a máquina.
void action_turn_off(System* system) {
    system->stateEvents = &STATE_OFF;
}

// Quando a porta é aberta ou fechada sem estar em preparo.
void action_door_open(System* system) {
    // Simplesmente ativa a flag da porta aberta.
    system->is_door_open = true;
}
void action_door_close(System* system) {
    // Simplesmente desativa a flag da porta aberta.
    system->is_door_open = false;
}

void action_start(System* system) {
    // TO-DO
}
void action_plus_temp(System* system) {
    printf("BTN OK em %llu us\n", time_us_64());
    system->temp += 5;
    if (system->temp > MAX_TEMP) {
        // Tentou aumentar a temperatura além do limite. Satura no limite e emite aviso.
        system->temp = MAX_TEMP;
        // TO-DO: Emitir aviso
    }
}
void action_minus_temp(System* system) {
    system->temp -= 5;
    if (system->temp < MIN_TEMP) {
        // Tentou diminuir a temperatura além do limite. Satura no limite e emite aviso.
        system->temp = MIN_TEMP;
        // TO-DO: Emitir aviso
    }
}
void action_plus_time(System* system) {
    system->time += 30;
    if (system->time > MAX_TIME) {
        // Tentou diminuir o tempo além do limite. Satura no limite e emite aviso.
        system->time = MAX_TIME;
        // TO-DO: Emitir aviso
    }
}
void action_minus_time(System* system) {
    system->time -= 30;
    if (system->time < MIN_TIME) {
        // Tentou diminuir o tempo além do limite. Satura no limite e emite aviso.
        system->time = MIN_TIME;
        // TO-DO: Emitir aviso
    }
}
void action_show_recipe_menu(System* system) {
    // TO-DO
}

// ------------------------------------------------
// STATE PREPARING
// ------------------------------------------------
void action_pause(System* system) {
    // TO-DO
}
void action_door_open_while_prep(System* system) {
    // TO-DO
}
void action_door_close_while_prep(System* system) {
    // TO-DO
}

// ------------------------------------------------
// STATE RECIPE MENU
// ------------------------------------------------
