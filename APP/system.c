#include "system.h"


void system_init(void)
{
	
	//清除 GPIOC 高 8 位的输出数据寄存器，保留低 8 位
	GPIOC->ODR &= 0x00ff;
	
	//将 GPIOC 高 8 位的输出数据寄存器设为高电平
	GPIOC->ODR |= ~(0x00 << 8);
	
	//置位 GPIOD 的第 2 位
	GPIOD->BSRR |= 0x01 << 2;
	
	//复位 GPIOD 的第 2 位
	GPIOD->BRR |= 0x01 << 2;
	
	
}
