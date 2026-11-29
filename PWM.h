#pragma once
#include <stdint.h>

#define PIN_PWM_FAN     16  // PWM0 A - Período 8ms (125Hz)
#define PIN_PWM_HEATER  18  // PWM1 A - Período 8ms (125Hz)

void pwm_ctrl_init(void);
void pwm_set_fan(uint8_t duty_percent);
void pwm_set_heater(uint8_t duty_percent);
void pwm_stop_all(void);