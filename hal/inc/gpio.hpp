#pragma once

#include "plib035.h"

namespace Hal {

class DigitalOut {
public:
    DigitalOut(GPIO_TypeDef* port, uint32_t pin)
        : port_(port), pin_(pin) {}

    void init() const {
        // Включаем тактирование нужного порта
        if (port_ == GPIOA) {
            RCU_AHBClkCmd(RCU_AHBClk_GPIOA, ENABLE);
            RCU_AHBRstCmd(RCU_AHBRst_GPIOA, ENABLE);
        } else if (port_ == GPIOB) {
            RCU_AHBClkCmd(RCU_AHBClk_GPIOB, ENABLE);
            RCU_AHBRstCmd(RCU_AHBRst_GPIOB, ENABLE);
        }

        GPIO_Init_TypeDef gpio_init;
        GPIO_StructInit(&gpio_init);
        gpio_init.Pin = pin_;
        gpio_init.Out = ENABLE;
        gpio_init.Digital = ENABLE;
        gpio_init.OutMode = GPIO_OutMode_PP;
        gpio_init.DriveMode = GPIO_DriveMode_HighFast;
        GPIO_Init(port_, &gpio_init);
    }

    void set() const    { GPIO_SetBits(port_, pin_); }
    void clear() const  { GPIO_ClearBits(port_, pin_); }
    void toggle() const { GPIO_ToggleBits(port_, pin_); }

private:
    GPIO_TypeDef* port_;
    uint32_t      pin_;
};

} // namespace Hal
