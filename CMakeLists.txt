cmake_minimum_required(VERSION 3.16)
project(STM32_baremetal_C)
set(PROJ_NAME stm32)
set(DIRECTORY "/home/jmfriedt/libopencm3"
    CACHE PATH "libopencm3 installation directory")
set(BOARD "stm32f103" CACHE STRING "Target board")
set_property(CACHE BOARD PROPERTY STRINGS stm32f103 stm32f100 stm32f4 stellaris pc)

# common to all boards
set(SRCS main_uart.c function.c display.c)

if(NOT BOARD STREQUAL "pc")
    set(CMAKE_C_COMPILER arm-none-eabi-gcc)
    set(COMMON_CFLAGS -Wall -Wextra -O2 -g -mthumb --static -nostartfiles)
    set(LINK_FLAGS -O2 -g "-L${DIRECTORY}/lib" -lm)
    include_directories("${DIRECTORY}/include")
else()
    set(CMAKE_C_COMPILER gcc)
endif()

# board specific
if(BOARD STREQUAL "stm32f103")
    list(APPEND COMMON_CFLAGS -DSTM32F1 -mcpu=cortex-m3)
    set(LINKER_SCRIPT stm32f1.ld)
    list(APPEND SRCS uart_f1.c)
    list(APPEND LINK_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/${LINKER_SCRIPT}" -lopencm3_stm32f1)
elseif(BOARD STREQUAL "stm32f100")
    list(APPEND COMMON_CFLAGS -DSTM32F1 -DSTM32F10X_LD_VL -mcpu=cortex-m3)
    set(LINKER_SCRIPT stm32f1.ld)
    list(APPEND SRCS uart_f1.c)
    list(APPEND LINK_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/${LINKER_SCRIPT}" -Wl,--gc-sections -Wl,--static -lopencm3_stm32f1 -lc -lnosys)
elseif(BOARD STREQUAL "stm32f4")
    list(APPEND COMMON_CFLAGS -DSTM32F4 -mcpu=cortex-m4 -mfloat-abi=hard -mfpu=fpv4-sp-d16)
    set(LINKER_SCRIPT stm32f4-discovery.ld)
    list(APPEND SRCS uart_f4.c)
    list(APPEND LINK_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/${LINKER_SCRIPT}" -lopencm3_stm32f4)
elseif(BOARD STREQUAL "stellaris")
    list(APPEND COMMON_CFLAGS -mhard-float -mfloat-abi=hard -mfpu=fpv4-sp-d16 -mcpu=cortex-m4)
    set(LINKER_SCRIPT stellaris.ld)
    list(APPEND SRCS uart_stellaris.c)
    list(APPEND LINK_FLAGS "-T${CMAKE_CURRENT_SOURCE_DIR}/${LINKER_SCRIPT}" -mhard-float -mfloat-abi=hard -mfpu=fpv4-sp-d16 -lopencm3_lm4f)
elseif(BOARD STREQUAL "pc")
    list(APPEND SRCS uart_pc.c)
else()
    message(FATAL_ERROR "Unsupported BOARD '${BOARD}'")
endif()

add_executable(${PROJ_NAME} ${SRCS})
target_compile_options(${PROJ_NAME} PRIVATE ${COMMON_CFLAGS})
if(NOT BOARD STREQUAL "pc")
    target_link_options(${PROJ_NAME} PRIVATE ${LINK_FLAGS})
endif()

set_target_properties(${PROJ_NAME} PROPERTIES SUFFIX ".elf")

if(NOT BOARD STREQUAL "pc")
    find_program(OBJCOPY arm-none-eabi-objcopy REQUIRED)
    add_custom_command(
        OUTPUT ${PROJ_NAME}.bin
        COMMAND ${OBJCOPY} -Obinary
                $<TARGET_FILE:${PROJ_NAME}>
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
        DEPENDS ${PROJ_NAME}
        COMMENT "Generating binary image"
    )

else()

    add_custom_command(
        OUTPUT ${PROJ_NAME}.bin
        COMMAND ${CMAKE_COMMAND} -E copy
                $<TARGET_FILE:${PROJ_NAME}>
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
        DEPENDS ${PROJ_NAME}
    )

endif()

add_custom_target(bin ALL DEPENDS ${PROJ_NAME}.bin)

# --------------------------------------------------
# Flash
# --------------------------------------------------

if(BOARD STREQUAL "stm32f103")

    add_custom_target(flash
        COMMAND stm32flash.sh -w
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
                /dev/ttyUSB0
        DEPENDS bin
    )

elseif(BOARD STREQUAL "stm32f100")

    add_custom_target(flash
        COMMAND st-flash write
                ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
                0x8000000
        DEPENDS bin
    )

endif()

# --------------------------------------------------
# QEMU
# --------------------------------------------------

if(BOARD STREQUAL "stm32f100")

    add_custom_target(qemu
        COMMAND qemu-system-arm
                -M stm32-vl-discovery
                -serial stdio
                -kernel ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
        DEPENDS bin
        USES_TERMINAL
    )

elseif(BOARD STREQUAL "stellaris")

    add_custom_target(qemu
        COMMAND qemu-system-arm
                -cpu cortex-m3
                -machine lm3s6965evb
                -nographic
                -vga none
                -net none
                -serial mon:stdio
                -kernel $<TARGET_FILE:${PROJ_NAME}>
        DEPENDS ${PROJ_NAME}
        USES_TERMINAL
    )

endif()

# --------------------------------------------------
# QEMU with GDB
# --------------------------------------------------

add_custom_target(qemu-gdb
    COMMAND qemu-system-arm
            -M stm32-vl-discovery
            -s
            -serial stdio
            -serial stdio
            -serial stdio
            -kernel ${CMAKE_CURRENT_BINARY_DIR}/${PROJ_NAME}.bin
    DEPENDS bin
    USES_TERMINAL
)

