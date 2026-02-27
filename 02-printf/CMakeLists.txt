cmake_minimum_required(VERSION 3.15)

# Параметры платформы/платы (важно задать до pico_sdk_import.cmake)
set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

# Подключаем Pico SDK
include(pico_sdk_import.cmake)

project(02_printf C CXX ASM)

# Инициализация Pico SDK
pico_sdk_init()

# Твой исполняемый файл - используем имя проекта
add_executable(02_printf
    main.c
)

# Линкуем нужные библиотеки Pico SDK
target_link_libraries(02_printf
    pico_stdlib
)

# Настройка вывода: отключаем UART, включаем USB
pico_enable_stdio_uart(02_printf 0)
pico_enable_stdio_usb(02_printf 1)

# Генерируем .uf2, .bin, .hex и т.п.
pico_add_extra_outputs(02_printf)