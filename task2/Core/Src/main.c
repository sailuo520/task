#include "stm32f7xx_ll_bus.h"
#include "stm32f7xx_ll_gpio.h"
#include "stm32f7xx_ll_rcc.h"
#include "SEGGER_RTT.h"

void LED_Init(void);
void KEY_Init(void);
void Delay_ms(uint32_t ms);

int main(void)
{
    uint8_t key_last = 1;
    uint8_t key_now;

    LED_Init();
    KEY_Init();
    SEGGER_RTT_Init();

    SEGGER_RTT_printf(0, "F7 LL Task2 Start\r\n");

    while (1)
    {
        key_now = LL_GPIO_IsInputPinSet(GPIOA, LL_GPIO_PIN_0);

        // 下降沿：按键按下
        if (key_last == 1 && key_now == 0)
        {
            SEGGER_RTT_printf(0, "KEY PA0 Pressed\r\n");
            LL_GPIO_TogglePin(GPIOB, LL_GPIO_PIN_0);
        }
        key_last = key_now;

        Delay_ms(20);
    }
}

void LED_Init(void)
{
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);

    LL_GPIO_InitTypeDef gpio_cfg = {0};
    gpio_cfg.Pin        = LL_GPIO_PIN_0;
    gpio_cfg.Mode       = LL_GPIO_MODE_OUTPUT;
    gpio_cfg.Speed      = LL_GPIO_SPEED_FREQ_LOW;
    gpio_cfg.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio_cfg.Pull       = LL_GPIO_PULL_NO;
    LL_GPIO_Init(GPIOB, &gpio_cfg);

    LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_0);
}

void KEY_Init(void)
{
    LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

    LL_GPIO_InitTypeDef gpio_cfg = {0};
    gpio_cfg.Pin  = LL_GPIO_PIN_0;
    gpio_cfg.Mode = LL_GPIO_MODE_INPUT;
    gpio_cfg.Pull = LL_GPIO_PULL_UP;
    LL_GPIO_Init(GPIOA, &gpio_cfg);
}

void Delay_ms(uint32_t ms)
{
    uint32_t i, j;
    for (i = 0; i < ms; i++)
        for (j = 0; j < 12000; j++);
}

