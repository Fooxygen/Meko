
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

cmake_minimum_required(VERSION 4.5)

project(Meko LANGUAGES CXX ASM)

set(MEKO_ARCH_FLAGS
    -march=rv64imac_zicsr
    -mabi=lp64
    -mcmodel=medany
)

add_executable(meko.elf
    src/arch/boot.s
    src/arch/memory/page/page.s
    src/arch/timer/timer.cpp
    src/arch/timer/timer.s
    src/arch/trap/trap.s

    src/kernel/memory/page/page_allocator.cpp
    src/kernel/memory/page/page_table.cpp
    src/kernel/thread/thread.cpp
    src/kernel/trap/trap.cpp

    src/driver/uart/uart.cpp

    src/lib/support/memory.cpp

    src/main.cpp
)

set_target_properties(meko.elf PROPERTIES
    CXX_STANDARD 23
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
    CXX_SCAN_FOR_MODULES OFF
    LINKER_LANGUAGE CXX
    LINK_DEPENDS "${CMAKE_SOURCE_DIR}/linker.ld"
)

target_include_directories(meko.elf PRIVATE ${CMAKE_SOURCE_DIR}/src)

target_compile_options(meko.elf PRIVATE
    ${MEKO_ARCH_FLAGS}
    $<$<COMPILE_LANGUAGE:CXX>:-O2>
    $<$<COMPILE_LANGUAGE:CXX>:-Wall>
    $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-ffreestanding>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-stack-protector>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-asynchronous-unwind-tables>
    $<$<COMPILE_LANGUAGE:CXX>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:CXX>:-fdata-sections>
)

target_link_options(meko.elf PRIVATE
    ${MEKO_ARCH_FLAGS}
    -T "${CMAKE_SOURCE_DIR}/linker.ld"
    -nostdlib
    -nostartfiles
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/meko.map
    -Wl,--no-warn-rwx-segments
)
