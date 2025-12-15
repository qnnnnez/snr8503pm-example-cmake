# zig-toolchain.cmake

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# Set the compiler to "zig"
set(CMAKE_C_COMPILER "zig")
set(CMAKE_CXX_COMPILER "zig")
set(CMAKE_ASM_COMPILER "zig")

# Set AR and RANLIB
set(CMAKE_AR "zig" CACHE FILEPATH "Archiver")
set(CMAKE_RANLIB "zig" CACHE FILEPATH "Ranlib")
set(CMAKE_C_COMPILER_AR "zig" CACHE FILEPATH "Archiver")
set(CMAKE_CXX_COMPILER_AR "zig" CACHE FILEPATH "Archiver")

# We need to use "ar" and "ranlib" subcommands, but CMake expects a path to a tool.
# Usually 'zig cc' handles this, but for static libraries CMake calls AR.
# Zig's "ar" is "zig ar". We can try to rely on default detection or force it.
# However, "zig ar" works like "llvm-ar".
# A better way might be finding "llvm-ar" if zig puts it in path, or wrapping it.
# But simply:
set(CMAKE_AR "zig" CACHE STRING "" FORCE)
set(CMAKE_C_ARCHIVE_CREATE "<CMAKE_AR> ar rcs <TARGET> <OBJECTS>")
set(CMAKE_CXX_ARCHIVE_CREATE "<CMAKE_AR> ar rcs <TARGET> <OBJECTS>")
set(CMAKE_ASM_ARCHIVE_CREATE "<CMAKE_AR> ar rcs <TARGET> <OBJECTS>")

set(CMAKE_RANLIB "zig" CACHE STRING "" FORCE)
set(CMAKE_C_ARCHIVE_FINISH "<CMAKE_RANLIB> ranlib <TARGET>")
set(CMAKE_CXX_ARCHIVE_FINISH "<CMAKE_RANLIB> ranlib <TARGET>")
set(CMAKE_ASM_ARCHIVE_FINISH "<CMAKE_RANLIB> ranlib <TARGET>")

# Target definition
set(ZIG_TARGET "thumb-freestanding-eabi")
set(ZIG_CPU "-mcpu=cortex_m0")

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Flags
# We need to pass 'cc' as the first argument to zig, but CMake puts flags after the compiler executable.
# However, CMAKE_<LANG>_COMPILER_ARG1 can be used for the first argument.
set(CMAKE_C_COMPILER_ARG1 "cc")
set(CMAKE_CXX_COMPILER_ARG1 "c++")
set(CMAKE_ASM_COMPILER_ARG1 "cc")

set(COMMON_FLAGS "-target ${ZIG_TARGET} ${ZIG_CPU}")
set(CMAKE_C_FLAGS_INIT "${COMMON_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "-target ${ZIG_TARGET} ${ZIG_CPU}")
set(CMAKE_ASM_FLAGS_INIT "${COMMON_FLAGS}")

# Tell CMake it's Clang-like
set(CMAKE_C_COMPILER_ID "Clang")
set(CMAKE_CXX_COMPILER_ID "Clang")
set(CMAKE_ASM_COMPILER_ID "Clang")
