#include "led_app.h"

uint8_t ucLed[8];

void led_disp(uint8_t *ucLed)
{
    uint8_t temp = 0x00;
    static uint8_t temp_old = 0xff;

    for(int i = 0; i < 8; i++)
    {
        temp |= ucLed[i] << (i);
    }

    if(temp != temp_old)
    {
        GPIOC->ODR &= 0x00ff;
        GPIOC->ODR |= ~(temp << 8);
        GPIOD->BSRR |= 0x01 << 2;
        GPIOD->BRR |= 0x01 << 2;
        temp_old = temp;
    }
    
}

void led_proc(void)
{
    led_disp(ucLed);

    ucLed[0] = (lcd_disp_mode == 0);
    ucLed[1] = ((int)adc_value[1] > ph_value);
     
}
