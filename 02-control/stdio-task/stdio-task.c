#include "stdio-task.h"
#include <stdio.h>
#include "pico/stdlib.h"

#define COMMAND_BUF_LEN 128

static char command[COMMAND_BUF_LEN] = { 0 };
static int command_buf_idx;

void stdio_task_init()
{
    command_buf_idx = 0;
}

char* stdio_task_handle()
{
    int symbol = getchar_timeout_us(0);

    if (symbol == PICO_ERROR_TIMEOUT)
    {
        return NULL;
    }

    // Эхо: отправляем символ обратно
    putchar(symbol);

    // Проверяем нажатие Enter (возврат каретки или новая строка)
    if (symbol == '\r' || symbol == '\n')
    {
        command[command_buf_idx] = '\0';
        command_buf_idx = 0;

        printf("received string: '%s'\n", command);
        return command;
    }

    // Проверка переполнения буфера
    if (command_buf_idx >= COMMAND_BUF_LEN - 1)
    {
        command_buf_idx = 0;
        return NULL;
    }

    // Добавляем символ в буфер
    command[command_buf_idx] = symbol;
    command_buf_idx++;

    return NULL;
}