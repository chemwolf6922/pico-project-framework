cmake_minimum_required(VERSION 3.13...3.27)

if (NOT DEFINED ENV{PICO_BOARD} AND NOT DEFINED ENV{PICO_PLATFORM} AND NOT DEFINED PICO_PLATFORM)
    set(PICO_BOARD pico CACHE STRING "Target board: pico (RP2040) or pico2 (RP2350)")
endif()

include(pico_sdk_import.cmake)

get_filename_component(app_name "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
project(${app_name} C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()
include("$ENV{PICO_FREERTOS_PATH}/CMakeLists.txt")

add_executable(${PROJECT_NAME}
    main.c
    tev/tev.c
    tev/list.c
    tev/heap/heap.c
    tev/map/map.c
    tev_irq_injector/tev_irq_injector.c
)
target_include_directories(${PROJECT_NAME} PRIVATE tev_irq_injector)
target_include_directories(${PROJECT_NAME} SYSTEM PRIVATE tev tev/map)
target_compile_definitions(${PROJECT_NAME} PRIVATE USE_SIMPLE_HASH)
target_link_libraries(${PROJECT_NAME} PRIVATE pico_stdlib freertos)
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_add_extra_outputs(${PROJECT_NAME})
