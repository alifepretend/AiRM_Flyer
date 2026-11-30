#pragma once
#include <stdbool.h>
#include "Misc.h"

void Sensor_init();

void Sensor_process(System* system);

float Sensor_getTemperature();

bool Sensor_isDoorOpen();