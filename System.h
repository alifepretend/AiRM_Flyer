#pragma once
#include "Misc.h"

extern Screen screen;
extern Loop loop;

void system_init(void);
void setScreen(Screen screen);
void system_process(void);