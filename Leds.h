#pragma once
#include <stdint.h>

#define PIN_LED_STATUS 14 // led para alertas
#define PIN_LED_HEATER 15 // led para aquecedor?

typedef enum {
    LED_STATUS = 0,
    LED_HEATER,
    LED_COUNT
} LedId;

// inicializa o mutex
void leds_init_sync(void);

// configuração dos gpios e leds
void leds_init(void);

// comandos chamados pelo core 0
void leds_on(LedId id);
void leds_off(LedId id);
void leds_blink(LedId id, uint32_t period_ms);  // período para o ciclo completo
void leds_all_off(void);

// atualiza o estado físico e pisca pisca
void leds_process(void);