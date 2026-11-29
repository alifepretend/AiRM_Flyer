#pragma once
#include <stdint.h>
#include <stdbool.h>

#define N_RECIPES 7

typedef struct {
    char name[24];
    uint16_t mass;
    uint16_t time;
    bool flip_halfway;
    uint8_t temp;
    uint8_t air_speed;
} Recipe;

extern const Recipe recipes[N_RECIPES];