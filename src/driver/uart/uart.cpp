
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include "driver/uart/uart.hpp"

namespace driver {
    
    void uart_putchar(char c) {
        auto uart = reinterpret_cast<volatile uint8_t*>(kUartBase);
        while((uart[5] & 0b00100000) == 0) {}   // busy
        uart[0] = (uint8_t)c;
    }
}
