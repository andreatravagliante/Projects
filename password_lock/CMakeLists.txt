cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

project(password-lock C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()
add_executable(password-lock
	password-lock.c
)

target_link_libraries(password-lock
	pico_stdlib
	hardware_adc
	hardware_gpio
	
)

pico_add_extra_outputs(password-lock)
