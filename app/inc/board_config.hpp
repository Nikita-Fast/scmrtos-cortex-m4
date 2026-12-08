#pragma once

#include "plib035.h"

namespace Board {
    constexpr uint32_t SysClkHz = 72000000;

    // Настройка пина светодиода
    GPIO_TypeDef* const LedPort  = GPIOB;
    constexpr uint32_t  LedPin   = GPIO_Pin_0;

    // Настройка UART0 (пример: UART0_TX -> GPIOB10, UART0_RX -> GPIOB11)
    GPIO_TypeDef* const UartPort = GPIOB;
    constexpr uint32_t  UartTxPin = GPIO_Pin_10;
    constexpr uint32_t  UartRxPin = GPIO_Pin_11;
    constexpr uint32_t  UartBaud  = 115200;
}

