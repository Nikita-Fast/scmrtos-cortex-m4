#include "uart.hpp"

namespace Hal {

void Uart0::init(GPIO_TypeDef* port, uint32_t tx_pin, uint32_t rx_pin, uint32_t baudrate) {
    // 1. Тактирование GPIO и UART0
    if (port == GPIOA) {
        RCU_AHBClkCmd(RCU_AHBClk_GPIOA, ENABLE);
        RCU_AHBRstCmd(RCU_AHBRst_GPIOA, ENABLE);
    } else {
        RCU_AHBClkCmd(RCU_AHBClk_GPIOB, ENABLE);
        RCU_AHBRstCmd(RCU_AHBRst_GPIOB, ENABLE);
    }

    // Тактирование UART0 от системной частоты (PLL)
    RCU_UARTClkConfig(UART0_Num, RCU_PeriphClk_PLLClk, 0, DISABLE);
    RCU_UARTClkCmd(UART0_Num, ENABLE);
    RCU_UARTRstCmd(UART0_Num, ENABLE);

    // 2. Настройка выводов в режим альтернативной функции
    GPIO_Init_TypeDef gpio_init;
    GPIO_StructInit(&gpio_init);
    gpio_init.Pin = tx_pin | rx_pin;
    gpio_init.AltFunc = ENABLE;
    gpio_init.OutMode = GPIO_OutMode_PP;
    gpio_init.DriveMode = GPIO_DriveMode_HighFast;
    GPIO_Init(port, &gpio_init);

    // Подтяжка RX к питанию, чтобы не ловить шум при отключенном кабеле
    GPIO_PullModeConfig(port, rx_pin, GPIO_PullMode_PU);

    // 3. Тактирование UART0 от OSE (раз в проекте задан -DSYSCLK_OSE)
    RCU_UARTClkConfig(UART0_Num, RCU_PeriphClk_OSEClk, 0, DISABLE);
    RCU_UARTClkCmd(UART0_Num, ENABLE);
    RCU_UARTRstCmd(UART0_Num, ENABLE);

    // 4. Конфигурация UART0 (8N1, без аппаратного управления потоком)
    UART_Init_TypeDef uart_init;
    UART_StructInit(&uart_init);
    uart_init.BaudRate = baudrate;
    uart_init.DataWidth = UART_DataWidth_8;
    uart_init.StopBit = UART_StopBit_1;
    uart_init.ParityBit = UART_ParityBit_Disable;
    uart_init.FIFO = ENABLE;
    uart_init.Tx = ENABLE;
    uart_init.Rx = ENABLE;

    UART_Init(UART0, &uart_init);
    UART_Cmd(UART0, ENABLE);
}

void Uart0::writeByte(uint8_t byte) {
    // Ждем, пока освободится место в TX FIFO
    while (UART_FlagStatus(UART0, UART_Flag_TxFIFOFull) == SET) {
    }
    UART_SendData(UART0, byte);
}

void Uart0::writeString(const char* str) {
    if (!str) return;
    while (*str != '\0') {
        writeByte(static_cast<uint8_t>(*str++));
    }
}

} // namespace Hal
