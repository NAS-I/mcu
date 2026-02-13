cmake_minimum_required(VERSION 3.15)

# Параметры платформы/платы (важно задать до pico_sdk_import.cmake)
set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

# Подключаем Pico SDK
include(pico_sdk_import.cmake)

project(01_blink C CXX ASM)

# Инициализация Pico SDK
pico_sdk_init()

# Твой исполняемый файл
add_executable(01_blink
    ${CMAKE_CURRENT_LIST_DIR}/main.c
)

# Линкуем нужные библиотеки Pico SDK
target_link_libraries(01_blink
    pico_stdlib
)

# Если у тебя реально есть кастомный linker script (как в задании)
pico_set_linker_script(01_blink ${CMAKE_CURRENT_LIST_DIR}/memmap_rp2040.ld)

# Генерим .uf2, .bin, .hex и т.п.
pico_add_extra_outputs(01_blink)
