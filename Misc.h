#pragma once
#include <stdint.h>
// #include "Events.h"

#define MAX_TEMP 220            // 220°C
#define MIN_TEMP 20             // 20°C
#define MAX_TIME (2*60*60)      // 2 horas em segundos
#define MIN_TIME 0

// GPIO dos botões
#define BUTTON_ON_OFF 6
#define BUTTON_PLUS_TEMP 7
#define BUTTON_MINUS_TEMP 8
#define BUTTON_PLUS_TIME 9
#define BUTTON_MINUS_TIME 10
#define BUTTON_RECIPES 11

// GPIO dos sensores
#define DOOR_SENSOR 12
#define TEMP_SENSOR 26

#define START_TEMP 120

typedef void (*Screen) ();

typedef void (*Loop) ();

typedef struct System System;

typedef void (*Event)(System* system);

typedef struct {
    Event onOnOffBtn;
    Event onStartPauseBtn;
    Event onTempPlusBtn;
    Event onTempMinusBtn;
    Event onTimePlusBtn;
    Event onTimeMinusBtn;
    Event onRecipeBtn;
    Event onDoorOpen;
    Event onDoorClose;
    Event drawScreen;
} StateEvents;

struct System {
    uint8_t on : 1;
    uint8_t prep : 1;
    uint8_t is_door_open : 1;
    uint32_t time;              // Em segundos
    uint8_t temp;               // Em °C
    const StateEvents* stateEvents;
};   
