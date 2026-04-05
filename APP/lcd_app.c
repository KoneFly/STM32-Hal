#include "lcd_app.h"



//LCD显示函数
void LcdSprintf(uint8_t Line,char *format,...)
{
    char String[21];   //缓冲区用于存储格式化后的字符串
    va_list arg;      //存储可变参数列表
    va_start(arg, format); //初始化可变参数列表
    vsprintf(String, format, arg);  //将格式化后的字符串存储到String中
    va_end(arg);  //清理可变参数列表
    LCD_DisplayStringLine(Line, (uint8_t *)String);  //调用LCD显示函数显示字符串
}


uint8_t lcd_disp_mode;  //LCD显示模式变量，用于控制LCD的显示模式
uint8_t count = 0;  //计数变量， 用于记录显示的计数值
uint16_t ph_value = 2000;
uint16_t pd_value = 1000;
uint16_t vh_value = 0;
uint16_t vd_value = 0;
void lcd_proc(void)
{
    switch (lcd_disp_mode)  //根据LCD显示模式变量的值执行不同的显示操作
    {
        case 0:
            LcdSprintf(Line1,"        DATA");
            LcdSprintf(Line3,"   R37=%d  ",(int)adc_value[1]);
            LcdSprintf(Line4,"   R38=%d  ",(int)adc_value[0]);
        break;
        case 1:
            LcdSprintf(Line1,"        PARA");
            LcdSprintf(Line3,"   PD=%d  ",pd_value);
            LcdSprintf(Line4,"   PH=%d  ",ph_value);
        break;
        case 2:
            LcdSprintf(Line1,"        RECD");
            LcdSprintf(Line3,"   VH=%d   ",vh_value);
            LcdSprintf(Line4,"   VD=%d   ",vd_value);
        break;
    }
}
