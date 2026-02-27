#include "protocol-task.h"
#include <stdio.h>
#include <string.h>

// Статические переменные для хранения указателя на массив команд и его размера
static api_t* api = NULL;
static int commands_count = 0;

void protocol_task_init(api_t* device_api)
{
    // Сохраняем указатель на массив команд
    api = device_api;

    // Подсчитываем количество команд (до первой NULL-записи)
    commands_count = 0;
    while (api[commands_count].command_name != NULL)
    {
        commands_count++;
    }
}

// Геттер для получения указателя на массив команд - ЭТА ФУНКЦИЯ БЫЛА ПРОПУЩЕНА!
api_t* protocol_task_get_api(void)
{
    return api;
}

// Геттер для получения количества команд - ЭТА ФУНКЦИЯ БЫЛА ПРОПУЩЕНА!
int protocol_task_get_commands_count(void)
{
    return commands_count;
}

void protocol_task_handle(char* command_string)
{
    // Проверка, что команда не пустая
    if (!command_string)
    {
        return;
    }

    // Логика обработки полученной строки: делим на команду и аргументы
    const char* command_name = command_string;
    const char* command_args = NULL;

    // Ищем пробел в строке
    char* space_symbol = strchr(command_string, ' ');
    if (space_symbol)
    {
        *space_symbol = '\0';        // Разделяем строку
        command_args = space_symbol + 1;  // Аргументы - после пробела
    }
    else
    {
        command_args = "";  // Нет аргументов
    }

    // Вывод найденных имени команды и аргументов (для отладки)
    printf("command: '%s', args: '%s'\n", command_name, command_args);

    // Поиск команды в массиве
    for (int i = 0; i < commands_count; i++)
    {
        // Сравниваем имя команды с именем в массиве
        if (strcmp(command_name, api[i].command_name) == 0)
        {
            // Команда найдена - вызываем колбэк
            api[i].command_callback(command_args);
            return;
        }
    }

    // Если команда не найдена
    printf("Error: unknown command '%s'\n", command_name);
    return;
}