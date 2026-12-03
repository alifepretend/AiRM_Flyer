#include "Actions.h"
#include "Events.h"
#include <stdbool.h>
#include "hardware/timer.h"
#include <stdio.h>
#include "Recipes.h"
#include "Sensor.h"
#include "stdlib.h"

int abs_(int a) {
    return abs(a);
}

#define s_TO_us (1000000ULL)
#define min_IN_us 60000000ULL

// ------------------------------------------------
// STATE OFF
// ------------------------------------------------

// Inicia do zero o sistema na tela de configuração.
void action_turn_on(System* system) {
    system->stateEvents = &STATE_MAIN_MENU;
    system->on = true;
    printf("Turned on!");
}

// ------------------------------------------------
// STATE MAIN_MENU
// ------------------------------------------------

// Desliga a máquina.
void action_turn_off(System* system) {
    system->stateEvents = &STATE_OFF;
    system->on = false;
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
    if (system->remaining_time <= 0) {
        // TO-DO: Emitir aviso
        return;
    }

    system->process.start_time = time_us_64();
    system->process.prepare_time = system->remaining_time*s_TO_us;
    system->process.fan_speed = 80;
    system->process.process_type = CUSTOM;
    system->process.current_temp = Sensor_getTemperature();
    system->prep = true;
    system->stateEvents = &STATE_PREPARING;
    system->process.stage = PRE_AQUECIMENTO;
    system->process.processLoop = process_pre_aquecimento;
}

void action_plus_temp(System* system) {
    printf("BTN OK em %llu us\n", time_us_64());
    system->target_temp += 5;
    if (system->target_temp > MAX_TEMP) {
        // Tentou aumentar a temperatura além do limite. Satura no limite e emite aviso.
        system->target_temp = MAX_TEMP;
        // TO-DO: Emitir aviso
    }
}
void action_minus_temp(System* system) {
    system->target_temp -= 5;
    if (system->target_temp < MIN_TEMP) {
        // Tentou diminuir a temperatura além do limite. Satura no limite e emite aviso.
        system->target_temp = MIN_TEMP;
        // TO-DO: Emitir aviso
    }
}
void action_plus_time(System* system) {
    system->remaining_time += 30;
    if (system->remaining_time > MAX_TIME) {
        // Tentou diminuir o tempo além do limite. Satura no limite e emite aviso.
        system->remaining_time = MAX_TIME;
        // TO-DO: Emitir aviso
    }
}
void action_minus_time(System* system) {
    system->remaining_time -= 30;
    if (system->remaining_time < MIN_TIME) {
        // Tentou diminuir o tempo além do limite. Satura no limite e emite aviso.
        system->remaining_time = MIN_TIME;
        // TO-DO: Emitir aviso
    }
}
void action_show_recipe_menu(System* system) {
    system->stateEvents = &STATE_RECIPE_MENU;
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
void action_next_recipe(System* system) {
    if (system->cursor_index != system->scroll_top_index) {
        system->scroll_top_index++;
    }
    system->cursor_index++;

    system->cursor_index %= N_RECIPES;
    system->scroll_top_index %= N_RECIPES;
}
void action_prev_recipe(System* system) {
    if (system->cursor_index == system->scroll_top_index) {
        system->scroll_top_index--;
    }
    system->cursor_index--;

    if (system->cursor_index < 0) system->cursor_index += N_RECIPES;
    if (system->scroll_top_index < 0) system->scroll_top_index += N_RECIPES;
}
void action_choose_recipe(System* system) {
    system->process.recipe = &recipes[system->cursor_index];
    system->process.quantity_modifier = 0;
    system->process.mass = system->process.recipe->base_mass;
    system->stateEvents = &STATE_SET_QUANTITY;
    
}
void action_show_main_menu(System* system) {
    system->stateEvents = &STATE_MAIN_MENU;
}


// ------------------------------------------------
// STATE SET QUANTITY
// ------------------------------------------------

void action_set_quantity(System* system) {
    system->stateEvents = &STATE_PREPARING;
    system->process.start_time = time_us_64();
    system->process.processLoop = process_pre_aquecimento;
    system->process.process_type = RECIPE;
    system->prep = true;
}

void action_plus_quantity(System* system) {
    system->process.quantity_modifier++;
    system->process.mass = system->process.recipe->base_mass + 100*system->process.quantity_modifier;
    system->process.prepare_time = system->process.recipe->time*s_TO_us + min_IN_us*system->process.quantity_modifier;
    system->process.fan_speed = (uint8_t)((float)system->process.recipe->air_speed * (1.0f + 0.05f*system->process.quantity_modifier));
    if (system->process.fan_speed > 100)
        system->process.fan_speed = 100;
}

void action_minus_quantity(System* system) {
    if (system->process.quantity_modifier > 0) {
        system->process.quantity_modifier--;
        system->process.mass = system->process.recipe->base_mass + 100*system->process.quantity_modifier;
        system->process.prepare_time = system->process.recipe->time*s_TO_us + min_IN_us*system->process.quantity_modifier;
        system->process.fan_speed = (uint8_t)((float)system->process.recipe->air_speed * (1.0f + 0.05f*system->process.quantity_modifier));
    }
}
