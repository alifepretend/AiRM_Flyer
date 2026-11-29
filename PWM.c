#include "PWM.h"
#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

#define PWM_WRAP_8MS 7999 // 8000ticks - 1

static uint slice_fan;
static uint chan_fan;
static uint slice_heater;
static uint chan_heater;

static void init_pwm_pin(uint pin, uint *slice_out, uint *chan_out) {
    gpio_set_function(pin, GPIO_FUNC_PWM);      // entrega o controle do pino para o periférico PWM

    *slice_out = pwm_gpio_to_slice_num(pin);    // pega o slice do PWM que controla o pino
    *chan_out = pwm_gpio_to_channel(pin);

    float clkdiv = (float)clock_get_hz(clk_sys) / 1000000.0f; // clock do sistema em MHz

    pwm_config cfg = pwm_get_default_config();
    pwm_config_set_clkdiv(&cfg, clkdiv);
    pwm_config_set_wrap(&cfg, PWM_WRAP_8MS );

    pwm_init(*slice_out, &cfg, true); // começa com ele ligado
    pwm_set_chan_level(*slice_out, *chan_out, 0); // duty cycle em 0% no inicio
}

void pwm_ctrl_init(void) {
    init_pwm_pin(PIN_PWM_FAN, &slice_fan, &chan_fan);
    init_pwm_pin(PIN_PWM_HEATER, &slice_heater, &chan_heater);

}

void pwm_set_fan(uint8_t duty_percent) {
    if (duty_percent > 100) duty_percent = 100;

    uint16_t level = (uint16_t)duty_percent * 80; // pois na verdade estamos enviando os wraps do clock
    pem_set_chan_level(slice_fan, chan_fan, level);
}

void pwm_set_heater(uint8_t duty_percent) {
    if (duty_percent > 100) duty_percent = 100;

    uint16_t level = (uint16_t)duty_percent * 80; // pois na verdade estamos enviando os wraps do clock
    pem_set_chan_level(slice_heater, chan_heater, level);
}

void pwm_stop_all(void) {
    pwm_set_fan(0);
    pwm_set_heater(0);
}