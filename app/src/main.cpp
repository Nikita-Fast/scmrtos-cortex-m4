#include "plib035.h"
#include "board_config.hpp"
#include "gpio.hpp"
#include "uart.hpp"

namespace {
    volatile uint32_t g_ms_ticks = 0;

    void delayMs(uint32_t ms) {
        const uint32_t start = g_ms_ticks;
        while ((g_ms_ticks - start) < ms) {
            __NOP();
        }
    }
}

// Обработчик прерывания SysTick должен иметь C-линковку
extern "C" void SysTick_Handler(void) {
    g_ms_ticks = g_ms_ticks + 1;
}

int main() {
    if (RCU_PLL_AutoConfig(Board::SysClkHz, RCU_PLL_Ref_OSEClk) != OK) {
        while (1) {
        };
    }
    // Инициализация тактирования (обычно SystemInit() вызывается в startup_K1921VK035.S,
    // но обновление переменной SystemCoreClock гарантирует верный расчет бодрейта UART)
    SystemCoreClockUpdate();

    // Настраиваем SysTick на прерывание раз в 1 мс
    SysTick_Config(SystemCoreClock / 1000);

    // Инициализация периферии
    Hal::DigitalOut status_led(Board::LedPort, Board::LedPin);
    status_led.init();

    Hal::Uart0::init(Board::UartPort, Board::UartTxPin, Board::UartRxPin, Board::UartBaud);

    // Приветственное сообщение
    Hal::Uart0::writeString("\r\n====================================\r\n");
    Hal::Uart0::writeString("K1921VK035 base firmware started!\r\n");
    Hal::Uart0::writeString("UART0 @ 115200 8N1 OK\r\n");
    Hal::Uart0::writeString("====================================\r\n");

    while (true) {
        status_led.toggle();
        Hal::Uart0::writeString("Ping...\r\n");
        delayMs(500);
    }
}
