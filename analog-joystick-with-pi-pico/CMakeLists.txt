cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(joystick C CXX ASM)
pico_sdk_init()

add_executable(joystick main.c)
target_link_libraries(joystick pico_stdlib)
target_link_libraries(joystick pico_stdlib hardware_adc)
pico_add_extra_outputs(joystick)

add_executable(wokwi_project
    src/main.c
    src/ssd1306.c      
)

target_include_directories(wokwi_project PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
)

target_link_libraries(wokwi_project
    pico_stdlib
    hardware_i2c
)
