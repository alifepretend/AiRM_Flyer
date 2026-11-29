#include <stdio.h>
#include "System.h"

//#define USE_CORE1

int main() {
   System_init();

    while (1) {
        System_loop();
    }
}
