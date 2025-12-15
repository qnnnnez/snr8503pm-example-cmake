set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# --- 寻找编译器 ---
# 在 Windows 上，只要 arm-none-eabi-gcc 在 PATH 里，CMake 通常能自动找到
# 如果找不到，可以显式指定绝对路径
find_program(CMAKE_C_COMPILER arm-none-eabi-gcc)
find_program(CMAKE_CXX_COMPILER arm-none-eabi-g++)
find_program(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
find_program(CMAKE_OBJCOPY arm-none-eabi-objcopy)
find_program(CMAKE_SIZE arm-none-eabi-size)

# --- 关键：指定裸机编译测试模式 ---
# 这能防止 CMake 在配置阶段尝试链接出 .exe 而报错
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# --- 全局编译参数 (M0 核心配置) ---
# -mthumb: M0 必须用 thumb 指令集
# -mcpu=cortex-m0: 指定架构
# --specs=nano.specs: 使用体积超小的标准库 (完美解决 memset 问题)
# --specs=nosys.specs: 提供桩函数，防止链接报错 (解决 _exit 等缺失问题)
set(MCU_FLAGS "-mthumb -mcpu=cortex-m0 --specs=nano.specs --specs=nosys.specs")

set(CMAKE_C_FLAGS "${MCU_FLAGS} -Wall -fdata-sections -ffunction-sections" CACHE INTERNAL "C Compiler options")
set(CMAKE_CXX_FLAGS "${MCU_FLAGS} -Wall -fdata-sections -ffunction-sections" CACHE INTERNAL "C++ Compiler options")
set(CMAKE_ASM_FLAGS "${MCU_FLAGS} -x assembler-with-cpp" CACHE INTERNAL "ASM Compiler options")

