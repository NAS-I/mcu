cmake_minimum_required(VERSION 3.15)

set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)

include(pico_sdk_import.cmake)

project(02_echo C CXX ASM)

pico_sdk_init()

add_executable(02_echo
    main.c
)

target_link_libraries(02_echo
    pico_stdlib
)

pico_enable_stdio_uart(02_echo 0)
pico_enable_stdio_usb(02_echo 1)

pico_add_extra_outputs(02_echo)