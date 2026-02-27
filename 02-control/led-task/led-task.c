#include "led-task.h"
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include <stdint.h>
#include <stdio.h>  // Добавляем для printf

// Константы
const uint LED_PIN = 25;              // Встроенный светодиод на Pico
static uint LED_BLINK_PERIOD_US = 500000;  // Период мигания в микросекундах

// Переменные состояния
static uint64_t led_ts;
static led_state_t led_state;
static bool led_blink_state;  // Текущее состояние для мигания (вкл/выкл)

void led_task_init(void)
{
    // Инициализация пина светодиода
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    // Начальное состояние - выключен
    led_state = LED_STATE_OFF;
    led_blink_state = false;
    gpio_put(LED_PIN, false);

    // Сброс метки времени
    led_ts = 0;
}

void led_task_handle(void)
{
    switch (led_state)
    {
    case LED_STATE_OFF:
        // Выключаем светодиод
        gpio_put(LED_PIN, false);
        led_blink_state = false;
        break;

    case LED_STATE_ON:
        // Включаем светодиод
        gpio_put(LED_PIN, true);
        led_blink_state = true;
        break;

    case LED_STATE_BLINK:
        // Неблокирующее мигание
        if (time_us_64() > led_ts)
        {
            // Переключаем состояние светодиода
            led_blink_state = !led_blink_state;
            gpio_put(LED_PIN, led_blink_state);

            // Устанавливаем следующее время переключения (половина периода)
            led_ts = time_us_64() + (LED_BLINK_PERIOD_US / 2);
        }
        break;

    default:
        break;
    }
}

void led_task_state_set(led_state_t state)
{
    led_state = state;

    // Сбрасываем таймер при переключении в режим мигания
    if (state == LED_STATE_BLINK)
    {
        led_ts = time_us_64() + (LED_BLINK_PERIOD_US / 2);
    }
}

// Функция для установки периода мигания
void led_task_set_blink_period_ms(uint32_t period_ms)
{
    if (period_ms > 0)
    {
        // Переводим миллисекунды в микросекунды
        LED_BLINK_PERIOD_US = period_ms * 1000;

        // Сбрасываем таймер, чтобы мигание продолжилось с новым периодом
        if (led_state == LED_STATE_BLINK)
        {
            led_ts = time_us_64() + (LED_BLINK_PERIOD_US / 2);
        }

        printf("Blink period set to %u ms (%u us)\n", period_ms, LED_BLINK_PERIOD_US);
    }
}