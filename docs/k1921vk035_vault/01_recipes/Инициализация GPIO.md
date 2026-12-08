---
type: recipe
mcu: K1921VK035
peripherals: []
sdk: plib035
status: draft
repo_path: ""
---
# Инициализация GPIO

## Суть решения 
Для инициализации GPIO необходимо включить тактирование нужного порта (GPIOA или GPIOB), вывести порт из состояния сброса (reset) и задать параметры пина через структуру `GPIO_Init_TypeDef`.
## Ключевые регистры и функции 
* **Регистры:** * 
	* Тактирование и сброс: `RCU->HCLKCFG`, `RCU->HRSTCFG` 
	* Настройка порта: `GPIOx->OUTENSET` (направление), `GPIOx->DENSET` (цифровой режим), `GPIOx->OUTMODE` (тип выхода), `GPIOx->DRIVEMODE` (нагрузочная способность и фронт) 
* **Функции `plib035`:** 
	* `void RCU_AHBClkCmd(uint32_t AHBClk, FunctionalState State)` — управление тактированием 
	* `void RCU_AHBRstCmd(uint32_t AHBRst, FunctionalState State)` — управление сбросом 
	* `void GPIO_StructInit(GPIO_Init_TypeDef* InitStruct)` — заполнение структуры значениями по умолчанию 
	* `void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_Init_TypeDef* InitStruct)` — применение настроек

## Подводные камни («грабли») 
> [!warning] Цифровой буфер 
> По умолчанию цифровой буфер пина выключен (аналоговый режим). Чтобы управлять уровнем пина или читать его состояние, обязательно установите `gpio_init.Digital = ENABLE;`. 

> [!note] Логика сброса (Reset) 
> В `plib035` вызов `RCU_AHBRstCmd(..., ENABLE)` **снимает** сигнал сброса (включает периферию в работу), а `DISABLE` — удерживает блок в сбросе.

## Примеры кода 

### 1. Пин на выход (управление уровнем со стороны МК)
```cpp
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
// Push-Pull (двухтактный выход)
gpio_init.OutMode = GPIO_OutMode_PP; 
// Высокая нагрузочная способность и крутой фронт
gpio_init.DriveMode = GPIO_DriveMode_HighFast; 
GPIO_Init(port_, &gpio_init);
```

### 2. Пин на вход (чтение состояния, например кнопки) 
```cpp 
GPIO_Init_TypeDef gpio_init; 
GPIO_StructInit(&gpio_init); 
gpio_init.Pin = pin_; 
// Режим входа 
gpio_init.Out = DISABLE; 
// Обязательно для чтения логического уровня 
gpio_init.Digital = ENABLE; 
// Внутренняя подтяжка к питанию (Pull-Up) 
gpio_init.PullMode = GPIO_PullMode_PU; 
GPIO_Init(port_, &gpio_init); 
```
## Источники
* Руководство пользователя К1921ВК035, раздел X.X (стр. XX)
