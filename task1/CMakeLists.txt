cmake_minimum_required(VERSION 3.20)
project(stm32f767_hal LANGUAGES C ASM)

set(MCU_FLAGS
    -mcpu=cortex-m7
    -mfpu=fpv5-d16
    -mfloat-abi=hard
    -mthumb
)

add_compile_options(
    ${MCU_FLAGS}
    -Wall
    -g
    -O0
)

add_link_options(
    ${MCU_FLAGS}
    -Wl,-T,${CMAKE_SOURCE_DIR}/STM32F767IGTX_FLASH.ld
)

add_definitions(-DSTM32F767xx)

include_directories(
    ${CMAKE_SOURCE_DIR}/Core/Inc
    ${CMAKE_SOURCE_DIR}/Drivers/STM32F7xx_HAL_Driver/Inc
    ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32F7xx/Include
    ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Include
    ${CMAKE_SOURCE_DIR}/RTT
)

file(GLOB HAL_SOURCES "${CMAKE_SOURCE_DIR}/Drivers/STM32F7xx_HAL_Driver/Src/*.c")
list(FILTER HAL_SOURCES EXCLUDE REGEX ".*template.*\\.c")

file(GLOB CORE_SOURCES "${CMAKE_SOURCE_DIR}/Core/Src/*.c")
file(GLOB RTT_SOURCES "${CMAKE_SOURCE_DIR}/RTT/*.c")

set(STARTUP_SOURCES "${CMAKE_SOURCE_DIR}/startup_stm32f767xx.s")

message("HAL: ${HAL_SOURCES}")
message("CORE: ${CORE_SOURCES}")
message("RTT: ${RTT_SOURCES}")

add_executable(${PROJECT_NAME}.elf
    ${CORE_SOURCES}
    ${HAL_SOURCES}
    ${RTT_SOURCES}
    ${STARTUP_SOURCES}
)

add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND arm-none-eabi-objcopy -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.hex
    COMMAND arm-none-eabi-objcopy -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${PROJECT_NAME}.bin
)
