cmake_minimum_required(VERSION 3.16)

# The toolchain should be loaded via command line: cmake -DCMAKE_TOOLCHAIN_FILE=arm-gcc-toolchain.cmake ..

project(snr8503pm-example C ASM)

# Global Configuration
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Source Files
file(GLOB_RECURSE SOURCES
    "AppFunction/*.c"
    "Kernal_Source/*.c"
    "SNR8503x_Periph_Driver/Source/*.c"
    "SEGGER_RTT/*.c"
    # Include our new startup file
    "SNR8503x_Periph_Driver/Source/startup_snr8503x_gcc.S"
    # "tiny-libc/src/*.c"
)

# Include Directories
include_directories(
    "Include"
    "SNR8503x_Periph_Driver/include"
    "lib/CMSIS_5/CMSIS/Core/Include"
    "SEGGER_RTT"
    "AppFunction"
    # "tiny-libc/include"
)

# Precompiled Libraries
set(LIBS
    "${CMAKE_CURRENT_SOURCE_DIR}/Kernal_Source/SNR_BLDC_SNLS_V1p0_PM.lib"
    "${CMAKE_CURRENT_SOURCE_DIR}/SNR8503x_Periph_Driver/Source/snr8503x_nvr.lib"
)

# Executable
add_executable(firmware.elf ${SOURCES})

# Compile Options
# Note: -target and -mcpu are already handled by the toolchain file
target_compile_options(firmware.elf PRIVATE
    -Os
    -g
    -Wall
    -Wno-unused-variable
    -Wno-unused-function
    -ffunction-sections
    -fdata-sections
    -fno-builtin
    -mthumb # Ensure thumb mode (implied by cortex-m0 but good to be explicit)
    -flto
    -finput-charset=utf-8
    -fexec-charset=utf-8
)

# Definitions
target_compile_definitions(firmware.elf PRIVATE
    SNR8503X # Assumed based on file naming, might need adjustment
)

# Link Options
target_link_options(firmware.elf PRIVATE
    -flto
    -T${CMAKE_CURRENT_SOURCE_DIR}/linker.ld
    LINKER:--gc-sections
    LINKER:--print-memory-usage
    LINKER:--entry=Reset_Handler
    LINKER:-Map=firmware.map
    # -nostdlib is handled by freestanding target usually, but explicit is okay
)

# Link Libraries
target_link_libraries(firmware.elf PRIVATE ${LIBS})

# Post-build: Generate BIN and HEX
add_custom_command(TARGET firmware.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary firmware.elf firmware.bin
    COMMENT "Generating firmware.bin"
)
