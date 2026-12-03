#include <stdio.h>
#include <stdbool.h>
#include "System.h"
#include "Botoes.h"
#include "Display.h"
#include "PWM.h"
#include "Buzzer.h"

// A tela a ser desenhada.
Screen screen = NULL;

// O loop que roda continuamente.
Loop loop = NULL;

// estados internos da air fLyer
static bool sys_on = false;         // máquina on ou off
static bool sys_running = false;    // sua operação (cozer, aquecer)
static int target_temp = 0;         // temperatura alvo
static int target_time_sec = 0;     // tempo alvo em segundos

static void update_actuators(void) {
    if (!sys_on) {
        pwm_stop_all();
        leds_all_off();
        return;
    }

    if(btn_input_is_door_open()) {
        pwm_stop_all();
        leds_blink(LED_STATUS, 500); // pisca rápido para alertar porta aberta
        leds_off(LED_HEATER);
        return;
    }

    if(!sys_running) {
        pwm_stop_all();
        leds_off(LED_HEATER);
        leds_on(LED_STATUS); // led de status aceso
        return;
    }


    // valores provisórios momentaneas para testes
    pwm_set_fan(80);
    pwm_set_heater(75);
    leds_on(LED_STATUS);
    leds_on(LED_HEATER);
}

// atualização da tela
static void draw_screen() {
    char l0[17];
    char l1[17];

    if (!sys_on) {
        display_update("OFF", ""); // na real deveria ser totalmente off né eu acho
        return;
    }

    if (btn_input_is_door_open()) {
        display_update("PORTA ABERTA", "Sistema Pausado");
        return;
    }

    // formatação do tempo
    int min = target_time_sec / 60;
    int sec = target_time_sec % 60;

    snprintf(l0, sizeof(l0), "%ds", sys_running ? "COZINHANDO..." : "MODO MANUAL"));
    snprintf(l1, sizeof(l1), "T:%3dC %02d:%02d", target_temp, min, sec);
    display_update(l0, l1);
}

// callbacks dos potões e porta
// chamado após segurar o botão de ligar por 2 segundos ou 3 segundos
static void on_off_handler(void) {
    sys_on = !sys_on;
    if (!sys_on) {
        sys_running = false; // cancela o preparo atual
        buzzer_tone(1200, 300); // aviso sonoro de desligamento (grave)
    } else {
        buzzer_tone(2400, 300); // aviso sonoro de ligamento (mais agudo)
    }
    update_actuators();
    draw_screen();
}

// em GP6
static void start_pause_handler(void) {
    if (!sys_on || btn_input_is_door_open() || target_time_sec == 0) {
        return; // não faz nada se a máquina estiver desligada ou sem parâmetros válidos
    }
    sys_running = !sys_running; // alterna entre rodando e pausado
    buzzer_beep(100); // aviso sonoro de início/pausa
    update_actuators();
    draw_screen();
}

// em GP7 - temperatura - +5°C até 220°C    
static void plus_temp_handler(void) {
    if (!sys_on) return;
    buzzer_beep(50); // aviso sonoro de incremento
    if (target_temp <= 215) {
        target_temp += 5; // incrementa 5 graus
    }
    draw_screen();
}

// GP8: - temperatura - -5°C até 20°C
static void minus_temp_handler(void) {
    if (!sys_on) return;
    buzzer_beep(50); // aviso sonoro de decremento
    if (target_temp >= 25) {
        target_temp -= 5; // decrementa 5 graus
    }
    draw_screen();
}

//GP9: Tempo (+30s até  2 horas)
static void plus_time_handler(void) {
    if (!sys_on) return;
    buzzer_beep(50); // aviso sonoro de incremento
    if (target_time_sec <= 7200 - 30) { // 2 horas = 7200 segundos
        target_time_sec += 30; // incrementa 30 segundos
    }
    draw_screen();
}

//GP10: Tempo (-30s até 0s)
static void minus_time_handler(void) {
    if (!sys_on) return;
    buzzer_beep(50); // aviso sonoro de decremento
    if (target_time_sec >= 30) {
        target_time_sec -= 30; // decrementa 30 segundos
    }
    else target_time_sec = 0; // não permite tempo negativo
    draw_screen();
}

//GP11: Receitas (ainda não implementado)
static void recipes_handler(void) {         // beep amigável também?
    if (!sys_on || sys_running) return;
    buzzer_beep(100); // aviso sonoro de receita
    display_update("RECEITAS", "Em breve..."); // nos cinemas dia 17
}

//GP12: Porta aberta/fechada
static void door_open_handler(void) {
    if (!sys_on) {
    sys_running = false; // pausa a operação
    }
    buzzer_tone(1500, 250); // aviso sonoro de porta aberta
    update_actuators();
    draw_screen();
}

static void door_close_handler(void) {
    draw_screen();
}

void system_init(void) {
    ButtonsCallbacks callbacks = {
        .cb_on_off_btn = on_off_handler,
        .cb_start_pause_btn = start_pause_handler,
        .cb_plus_temp_btn = plus_temp_handler,
        .cb_minus_temp_btn = minus_temp_handler,
        .cb_plus_time_btn = plus_time_handler,
        .cb_minus_time_btn = minus_time_handler,
        .cb_recipes_btn = recipes_handler,
        .cb_door_open = door_open_handler,
        .cb_door_close = door_close_handler
    };
    btn_input_init(&callbacks);
    update_actuators();
    draw_screen();
}

void system_process(void) {
    btn_input_process(sys_on);

    if (loop != NULL) {
        loop();
    }
}