#include <stdio.h>
#include "pico/stdlib.h"

int main()
{
    stdio_init_all();

    printf("USB serial ready. Type into the serial terminal.\r\n");
    fflush(stdout);

    while (true) {
        int received = getchar_timeout_us(0);
        if (received != PICO_ERROR_TIMEOUT) {
            if (received >= 32 && received <= 126) {
                printf("Received: '%c' (0x%02X)\r\n",
                       (char)received, (unsigned int)received);
            } else {
                printf("Received byte: 0x%02X\r\n", (unsigned int)received);
            }
            fflush(stdout);
        } else {
            tight_loop_contents();
        }
    }
}
