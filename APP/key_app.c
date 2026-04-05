#include "key_app.h"

uint8_t key_val = 0;
uint8_t key_old = 0;
uint8_t key_down = 0;
uint8_t key_up = 0;

//按键扫描函数
uint8_t key_read(void)
{
    uint8_t temp = 0;

    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_0) == GPIO_PIN_RESET)
        temp = 1;
    
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_1) == GPIO_PIN_RESET)
        temp = 2;
    
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2) == GPIO_PIN_RESET)
        temp = 3;

    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0) == GPIO_PIN_RESET)
        temp = 4;

    return temp;
}

uint8_t flag;
uint32_t key_tick;
//按键处理函数
void key_proc(void)
{
    key_val = key_read(); //读取当前按键状态

    key_down = (key_val) & (key_val ^ key_old); //检测按键按下事件
    key_up = (~key_val) & (key_val ^ key_old); //检测按键释放事件

    key_old = key_val; //更新旧的按键状态


    if (key_down == 3)
    {
        if(lcd_disp_mode == 1)
        {
            flag ^= 1; //切换flag的值
        }

        else if (lcd_disp_mode == 2)
        {
            key_tick = uwTick; //记录当前时间戳
        }
    }
    
    if(key_up == 3)
    {
        if(lcd_disp_mode == 2)
        {
            if(uwTick - key_tick >= 1000) //如果按键持续时间大于1秒
            {
                vd_value = vh_value = 0;  //重置计数值
            }
        }
    }


    switch (key_down)
    {
        case 4:
        {
            if(++lcd_disp_mode == 3)
            {
                lcd_disp_mode = 0;
            }
        break;
        }
        
        case 1:
        {
            if(lcd_disp_mode == 1)
            {
                uint16_t *f = flag?&pd_value:&ph_value;
                *f += 100;
                if(*f >= 4096)
                {
                    *f = 4096;
                } 
            }
        break;
        }
        case 2:
        {
            if(lcd_disp_mode == 1)
            {
                uint16_t *f = flag?&pd_value:&ph_value;
                *f -= 100;
                if(*f >= 4096)
                {
                    *f = 0;
                }
            }
        break;
        }

    }
}
