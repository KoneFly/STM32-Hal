#include "led_app.h"

typedef struct
{
    GPIO_TypeDef *gpiox;   //指向GPIO端口的指针
    uint16_t pin;          //GPIO引脚号
    uint16_t ticks;        //用于计时的变量，去抖处理
    uint8_t level;        //当前按键电平状态
    uint8_t id;           //按键标识符号，可以用来区分不同的按键
    uint8_t state;        //按键状态,0表示释放,1表示按下
    uint8_t debouce_cnt; //去抖计数器,当按键状态发生变化时，开始计数，只有当计数达到一定值时才认为状态稳定
    uint8_t repeat;      //记录按键重复按下次数
} button;


button btns[4];         //定义一个按钮数组，包含4个按钮的状态信息

//按键初始化函数
void key_init(void)
{
    //初始化按键1
    btns[0].gpiox = GPIOB;
    btns[0].pin = GPIO_PIN_0;
    btns[0].level = 1;
    btns[0].id = 0;

    //初始化按键2
    btns[1].gpiox = GPIOB;
    btns[1].pin = GPIO_PIN_1;
    btns[1].level = 1;
    btns[1].id = 1;

    //初始化按键3
    btns[2].gpiox = GPIOB;
    btns[2].pin = GPIO_PIN_2;
    btns[2].level = 1;
    btns[2].id = 2;

    //初始化按键4
    btns[3].gpiox = GPIOA;
    btns[3].pin = GPIO_PIN_0;
    btns[3].level = 1;
    btns[3].id = 3;
}


//单个按键任务处理函数：消抖+状态机
void key_task(button *btn)
{
    //读取当前按键电平状态
    uint8_t gpio_level = HAL_GPIO_ReadPin(btn->gpiox, btn->pin);

    //按键状态大于0，递增计数器
    if(btn->state > 0)
    {
        btn->ticks++;
    }
    //如果当前按键电平状态与之前的状态不同,进行去抖处理
    if(gpio_level != btn->level)
    {
        //计数达到3次，确认电平变化
        if(++(btn->debouce_cnt) >= 3)
        {
            btn->debouce_cnt = 0; //重置去抖计数器
            btn->level = gpio_level; //更新按键电平状态
        }
    else
    {
        btn->debouce_cnt = 0; //电平没有变化，无需消抖，重置去抖计数器
    }

        //如果按键状态发生变化,按键状态机进行状态转换
        switch (btn->state)
        {
            case 0: //初始状态，等待按下
            if (btn->level == 0)  //按键被按下
            {
                btn->state = 1; //状态转换到按下状态
                btn->ticks = 0; //重置计时器
                btn->repeat = 1; //记录第一次按下
            }
            break;

            case 1: //按下状态，等待释放
            if (btn->level != 0) //稳定电平为高即按键被释放
            {
                if (btn->ticks >= 15)  //如果按键持续按下时间超过15个周期，认为是长按
                {
                    btn->repeat = 0; //标记为长按，避免和短按冲突
                }
                btn->state = 2; //状态转换到释放状态
                btn->ticks = 0; //重置计时器
            }
            break;

            case 2: //释放状态，等待按下
            if (btn->ticks >= 15) //如果按键持续释放时间超过15个周期，认为是短按
            {
                btn->state = 0; //状态转换回初始状态
            }
            else  //如果按键持续释放时间不足15个周期，认为是重复按下
            {
                if (btn->level == 0) //按键被再次按下
                {
                    btn->state = 1; //状态转换到按下状态
                    btn->ticks = 0; //重置计时器
                    btn->repeat++; //记录重复按下次数
                }
            }
            break;
        }
    }

    //按键状态处理函数
    void key_state(void)
    {
        for(uint8_t i = 0; i<4; i++)
        {
            key_task(&btns[i]); //处理每个按键的状态
        }       
    }