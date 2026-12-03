#pragma once
#include <stdbool.h>
#include "Misc.h"

void Sensor_init(System* system);

void Sensor_process(System* system);

float Sensor_getTemperature();