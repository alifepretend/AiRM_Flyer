#pragma once
#include <stdint.h>

#define PIN_BUZZER 13
#define BUZZER_DEFAULT_FREQ 2000 // é uma frequência audível, nem muito aguda nem grave

// inicializa o mutex para não dar problema de sincronização entre os cores
void buzzer_init_sync(void);

// configura todo o hardware do pwm no gp13
void buzzer_init(void);

// tocar o buzzer na frequência padrão por uma duração em milissegundos
void buzzer_beep(uint32_t duration_ms);

// tocar o buzzer em uma frequência específica por uma duração em milissegundos
void buzzer_tone(uint16_t freq_hz, uint32_t duration_ms);

// para parar o som
void buzzer_stop(void);

// para chamar no loop principal
void buzzer_process(void);
