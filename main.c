#include <stdio.h>
#include "System.h"
#include "Debug.h"

//#define USE_CORE1

int main() {
    System_init();
    Debug_init();

    while (1) {
        System_loop();
    }
}
