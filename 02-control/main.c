#include <stdio.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "stdio-task/stdio-task.h"
#include "protocol-task/protocol-task.h"
#include "led-task/led-task.h"

// Определяем имя и версию устройства
#define DEVICE_NAME "my-pico-device"
#define DEVICE_VRSN "v0.0.1"

// Прототипы функций-колбэков
void version_callback(const char* args);
void led_on_callback(const char* args);
void led_off_callback(const char* args);
void led_blink_callback(const char* args);
void led_blink_set_period_ms_callback(const char* args);
void help_callback(const char* args);
void mem_read_callback(const char* args);   // Новая функция для чтения памяти
void mem_write_callback(const char* args);  // Новая функция для записи в память

// Массив команд
api_t device_api[] =
{
    {"version", version_callback, "get device name and firmware version"},
    {"on", led_on_callback, "turn LED on"},
    {"off", led_off_callback, "turn LED off"},
    {"blink", led_blink_callback, "make LED blink"},
    {"set_period", led_blink_set_period_ms_callback, "set blink period in milliseconds"},
    {"mem", mem_read_callback, "read memory: mem <hex_address>"},      // Новая команда
    {"wmem", mem_write_callback, "write memory: wmem <hex_address> <hex_value>"}, // Новая команда
    {"help", help_callback, "print all available commands with descriptions"},
    {NULL, NULL, NULL},  // Признак конца массива
};

// Колбэк для команды version
void version_callback(const char* args)
{
    printf("device name: '%s', firmware version: %s\n", DEVICE_NAME, DEVICE_VRSN);
}

// Колбэк для команды on (включить светодиод)
void led_on_callback(const char* args)
{
    led_task_state_set(LED_STATE_ON);
    printf("LED turned ON\n");
}

// Колбэк для команды off (выключить светодиод)
void led_off_callback(const char* args)
{
    led_task_state_set(LED_STATE_OFF);
    printf("LED turned OFF\n");
}

// Колбэк для команды blink (мигать светодиодом)
void led_blink_callback(const char* args)
{
    led_task_state_set(LED_STATE_BLINK);
    printf("LED blinking started\n");
}

// Колбэк для команды set_period (установить период мигания)
void led_blink_set_period_ms_callback(const char* args)
{
    uint32_t period_ms = 0;

    // Парсим аргумент - ожидаем число
    int result = sscanf(args, "%u", &period_ms);

    if (result != 1 || period_ms == 0)
    {
        printf("Error: invalid period value. Usage: set_period <milliseconds>\n");
        return;
    }

    // Устанавливаем новый период мигания
    led_task_set_blink_period_ms(period_ms);
}

// НОВЫЙ КОЛБЭК: для команды mem (чтение памяти)
void mem_read_callback(const char* args)
{
    uint32_t addr = 0;

    // Парсим аргумент как шестнадцатеричное число
    int result = sscanf(args, "%x", &addr);

    if (result != 1)
    {
        printf("Error: invalid address. Usage: mem <hex_address>\n");
        return;
    }

    // Читаем значение по адресу
    volatile uint32_t* ptr = (volatile uint32_t*)addr;
    uint32_t value = *ptr;

    printf("Memory[0x%08x] = 0x%08x (%u)\n", addr, value, value);
}

// НОВЫЙ КОЛБЭК: для команды wmem (запись в память)
void mem_write_callback(const char* args)
{
    uint32_t addr = 0;
    uint32_t value = 0;

    // Парсим два аргумента как шестнадцатеричные числа
    int result = sscanf(args, "%x %x", &addr, &value);

    if (result != 2)
    {
        printf("Error: invalid arguments. Usage: wmem <hex_address> <hex_value>\n");
        return;
    }

    // Записываем значение по адресу
    volatile uint32_t* ptr = (volatile uint32_t*)addr;
    *ptr = value;

    printf("Written 0x%08x to memory[0x%08x]\n", value, addr);
}

// Колбэк для команды help (вывод всех команд)
void help_callback(const char* args)
{
    printf("\nAvailable commands:\n");
    printf("------------------\n");

    for (int i = 0; device_api[i].command_name != NULL; i++)
    {
        printf("  %-12s - %s\n",
            device_api[i].command_name,
            device_api[i].command_help);
    }
    printf("------------------\n");
}

int main() {
    // Инициализация стандартного ввода/вывода
    stdio_init_all();

    // Небольшая задержка для стабилизации USB-соединения
    sleep_ms(100);

    // Инициализация модулей
    stdio_task_init();
    led_task_init();
    protocol_task_init(device_api);

    printf("\n--- System Ready ---\n");
    printf("Type 'help' for available commands\n\n");

    // Бесконечный цикл без задержек
    while (true) {
        // Обработка светодиода
        led_task_handle();

        // Получаем строку от stdio-task
        char* command_string = stdio_task_handle();

        // Если строка получена (нажат Enter), передаём её в protocol-task
        if (command_string)
        {
            protocol_task_handle(command_string);
        }
    }

    return 0;
}