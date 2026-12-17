cmake_minimum_required(VERSION 3.20)

# 交叉配置，放最前面
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_CROSSCOMPILING TRUE)
# 关键：不尝试链接测试程序，只编译
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 清除隐式链接库，防止 Windows 库、image-version 参数
set(CMAKE_C_IMPLICIT_LINK_LIBRARIES "")
set(CMAKE_C_IMPLICIT_LINK_DIRECTORIES "")

project(stm32_f7_ll_task2 C ASM)

set(CPU_FLAGS "-mcpu=cortex-m7 -mthumb -mfpu=fpv5-sp-d16 -mfloat-abi=hard")
set(CMAKE_C_FLAGS "${CPU_FLAGS} -Wall -O0 -g -std=c99")
set(CMAKE_ASM_FLAGS "${CPU_FLAGS}")
set(LINK_FLAGS "${CPU_FLAGS} -Wl,-Map=app.map,--cref,-T${PROJECT_SOURCE_DIR}/STM32F767IGTX_FLASH.ld --specs=nano.specs --specs=nosys.specs")
set(CMAKE_EXE_LINKER_FLAGS "${LINK_FLAGS}")

add_definitions(
    -DSTM32F767xx
    -DUSE_FULL_LL_DRIVER
)

include_directories(
    ${PROJECT_SOURCE_DIR}/Core/Inc
    ${PROJECT_SOURCE_DIR}/rtt
    ${PROJECT_SOURCE_DIR}/Drivers/CMSIS/Include
    ${PROJECT_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32F7xx/Include
)

set(SOURCES
    Core/Src/main.c
    Core/Src/stm32f7xx_ll_gpio.c
    Core/Src/stm32f7xx_ll_rcc.c
    Core/Src/system_stm32f7xx.c
    Core/Src/syscalls.c
    Core/Src/sysmem.c
    rtt/SEGGER_RTT.c
    rtt/SEGGER_RTT_printf.c
    startup_stm32f767xx.s
)

add_executable(app.elf ${SOURCES})

add_custom_command(TARGET app.elf POST_BUILD
    COMMAND arm-none-eabi-objcopy -O binary app.elf app.bin
    COMMAND arm-none-eabi-objcopy -O ihex app.elf app.hex
    COMMAND arm-none-eabi-size app.elf
)
