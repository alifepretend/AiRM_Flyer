#pragma once
#include <stdbool.h>

void Sensors_init();

void Sensor_loop();

float Sensor_getTemperature();

bool Sensor_isDoorOpen();