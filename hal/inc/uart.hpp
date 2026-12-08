#pragma once

#include <cstdint>
#include <cstddef>
#include "plib035.h"

namespace Hal {

class Uart0 {
public:
    static void init(GPIO_TypeDef* port, uint32_t tx_pin, uint32_t rx_pin, uint32_t baudrate);
    static void writeByte(uint8_t byte);
    static void writeString(const char* str);
};

} // namespace Hal
