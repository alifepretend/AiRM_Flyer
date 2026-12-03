#include "Screen.h"
#include <stdio.h>
#include "Display.h"
#include "Recipes.h"
#include "Sensor.h"
#include <stdlib.h>

void offScreen(System* system) {
    display_update("", "");
}

void mainScreen(System* system) {
    static char line0[17] = {};
    static char line1[17] = {};

    uint32_t minutos = system->remaining_time / 60;
    uint32_t segundos = system->remaining_time % 60;

    snprintf(line0, sizeof(line0), "      %2lu:%02lu", minutos, segundos);
    snprintf(line1, sizeof(line1), "      %3lu\xDF" "C", system->target_temp);
    display_update(line0, line1);
};

void recipesScreen(System* system) {
    char line0[17] = {};
    char line1[17] = {};

    snprintf(line0, sizeof(line0), " %s", recipes[system->scroll_top_index].name);
    snprintf(line1, sizeof(line1), " %s", recipes[(system->scroll_top_index+1) % N_RECIPES].name);

    if (system->cursor_index == system->scroll_top_index) {
        line0[0] = '\x7E';
    } else {
        line1[0] = '\x7E';
    }

    display_update(line0, line1);
}

void setQuantityScreen(System* system) {
    char line1[17] = {};

    snprintf(line1, sizeof(line1), "%4d", system->process.mass);

    display_update(
        "Insira peso(g):",
        line1
    );
}

void processScreen(System* system) {
    if (system->process.stage == PRE_AQUECIMENTO) {
        preAquecimentoScreen(system);
    } else if (system->process.stage == VENTILACAO_COZIMENTO) {
        ventilacaoCozimentoScreen(system);
    } else {
        // TO-DO: O que fazer aqui?
    }
}

void preAquecimentoScreen(System* system) {
    int16_t current_temp = (int16_t)Sensor_getTemperature();
    char line1[17] = {};

    snprintf(line1, sizeof(line1), "%3lu\xDF" "C" " / %3lu\xDF" "C", current_temp, system->target_temp);

    display_update(
        " PRE-AQUECENDO ",
        line1
    );
}

void ventilacaoCozimentoScreen(System* system) {
    char line0[17] = {};
    char line1[17] = {};

    uint32_t minutos = system->remaining_time / 60;
    uint32_t segundos = system->remaining_time % 60;

    snprintf(line0, sizeof(line0), "      %2lu:%02lu", minutos, segundos);
    snprintf(line1, sizeof(line1), "      %3lu\xDF" "C", system->target_temp);
    display_update(line0, line1);
}