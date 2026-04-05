#ifndef BSP_SYSTEM_H
#define BSP_SYSTEM_H

#include "main.h"
#include "usart.h"
#include "rtc.h"
#include "stdio.h"
#include "string.h"
#include "stdarg.h"
#include "stdlib.h"
#include "stdint.h"
#include "lcd.h"
#include "system.h"
#include "scheduler.h"
#include "led_app.h"
#include "key_app.h"
#include "lcd_app.h"
#include "usart_app.h"
#include "ringbuffer.h"
#include "adc_app.h"
#include "i2c_hal.h"
#include "rtc_app.h"



extern uint16_t uart_rx_index;
extern uint32_t uart_rx_ticks;
extern uint8_t uart_rx_buffer[128];
extern uint8_t uart_rx_dma_buffer[128];
extern uint32_t dma_buff[2][30];
extern float adc_value[2];
extern uint8_t lcd_disp_mode;
extern uint16_t ph_value;
extern uint16_t pd_value;
extern uint16_t vh_value;
extern uint16_t vd_value;


#endif
