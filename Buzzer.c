#include "Buzzer.h"
#include "pico/stdlib.h"
#include "pico/mutex.h"
#include "hardware/pwm.h"
#include "hardware/clocks.h"

static uint slice_buzzer;
static uint chan_buzzer;

// variáveis compartilhadas entre cores
static mutex_t buzzer_mutex;
static uint16_t req_freq_hz = 0;
static uint32_t req_duration_ms = 0;
static volatile bool req_stop = false;
static volatile bool req_pending = false;

// para o controle no core 1
static bool is_playing = false;
static uint32_t stop_time_ms = 0;

static void buzzer_hw_set(uint16_t freq_hz) {
    if (freq_hz == 0) {
        pwm_set_chan_level(slice_buzzer, chan_buzzer, 0);
        return;
    }

    // com o pwm em 1MHz, o wrap é calculado como (1M / freq) - 1
    if (freq_hz < 20) freq_hz = 20; // limite inferior
    uint16_t wrap = (uint16_t)((1000000 / freq_hz) - 1);
    
    pwm_set_wrap(slice_buzzer, wrap);
    pwm_set_chan_level(slice_buzzer, chan_buzzer, wrap / 2); // para 50% duty cycle (ponto de maior volume)
    
}

void buzzer_init(void) {
    gpio_set_function(PIN_BUZZER, GPIO_FUNC_PWM);
    slice_buzzer = pwm_gpio_to_slice_num(PIN_BUZZER);
    chan_buzzer = pwm_gpio_to_channel(PIN_BUZZER);

    // configura o pwm para 1MHz
    float clkdiv = (float)clock_get_hz(clk_sys) / 1000000.0f;

    pwm_config cfg = pwm_get_default_config();
    pwm_config_set_clkdiv(&cfg, clkdiv);
    pwm_config_set_wrap(&cfg, 499); // wrap arbitrário

    pwm_init(slice_buzzer, &cfg, true);
    pwm_set_chan_level(slice_buzzer, chan_buzzer, 0); // inicialmente desligado
}

void buzzer_tone(uint16_t freq_hz, uint32_t duration_ms) {
    if (duration_ms == 0) return; // nada a fazer
    
    mutex_enter_blocking(&buzzer_mutex);
    req_freq_hz = freq_hz;
    req_duration_ms = duration_ms;
    req_stop = false;
    req_pending = true;
    mutex_exit(&buzzer_mutex);
}

void buzzer_beep(uint32_t duration_ms) {
    buzzer_tone(BUZZER_DEFAULT_FREQ, duration_ms);
}

void buzzer_stop(void) {
    mutex_enter_blocking(&buzzer_mutex);
    req_stop = true;
    req_pending = false;
    mutex_exit(&buzzer_mutex);
}

void buzzer_process(void) {
    uint32_t now_ms = to_ms_since_boot(get_absolute_time());

    if (req_pending || req_stop) {
        mutex_enter_blocking(&buzzer_mutex);
        bool do_stop = req_stop;
        bool do_play = req_pending;
        uint16_t freq = req_freq_hz;
        uint32_t dur = req_duration_ms;
        req_stop = false;
        req_pending = false;
        mutex_exit(&buzzer_mutex);  

        if (do_stop) {
            buzzer_hw_set(0);
            is_playing = false;
        } else if (do_play) {
            buzzer_hw_set(freq);
            stop_time_ms = now_ms + dur;
            is_playing = true;
        }
    }

    if (is_playing && (uint32_t)(now_ms - stop_time_ms) >= 0) {
        buzzer_hw_set(0);
        is_playing = false;
    }
}