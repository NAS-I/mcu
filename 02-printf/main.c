#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "stdio.h"
#define DEVICE_NAME "my-pico-device"
#define DEVICE_VRSN "v0.0.1"
int main() {
    stdio_init_all();
    while (true) {
        // Вывод сообщений в терминал
        printf("Hello World!\n");
        printf("Device name: '%s'\n", DEVICE_NAME);
        printf("Device version: '%s'\n", DEVICE_VRSN);
        printf("--------------------\n"); // Разделитель для удобства чтения

        // Пауза на 1 секунду
        sleep_ms(1000);
    }
    return 0;
}