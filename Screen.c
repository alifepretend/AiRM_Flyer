#include "Screen.h"
#include <stdio.h>
#include "Display.h"

void offScreen(System* system) {
    display_update("", "");
}

void mainScreen(System* system) {
    static char line0[17] = {};
    static char line1[17] = {};

    uint32_t minutos = system->time / 60;
    uint32_t segundos = system->time % 60;

    snprintf(line0, sizeof(line0), "      %02lu:%02lu", minutos, segundos);
    snprintf(line1, sizeof(line1), "     %03lu C", system->temp);
    display_update(line0, line1);
};

void recipesScreen(System* system) {

}