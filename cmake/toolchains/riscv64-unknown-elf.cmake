
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR riscv64)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

find_program(RISCV_GCC riscv64-unknown-elf-gcc
             HINTS "$ENV{RISCV_TOOLCHAIN_DIR}/bin" REQUIRED)
find_program(RISCV_GXX riscv64-unknown-elf-g++
             HINTS "$ENV{RISCV_TOOLCHAIN_DIR}/bin" REQUIRED)

set(CMAKE_C_COMPILER   ${RISCV_GCC})
set(CMAKE_CXX_COMPILER ${RISCV_GXX})
set(CMAKE_ASM_COMPILER ${RISCV_GCC})
