#include "scheduler.h"


//任务数量
uint8_t task_num;




typedef struct
{
	void (*task_func)(void);  //任务函数指针，指向要执行的任务函数
	uint32_t rate_ms;  				//任务执行周期，单位为毫秒，表示每隔多少毫秒执行一次该任务
	uint32_t last_run;				//上次执行时间，单位为毫秒，记录上次执行该任务的时间戳，用于计算下一次执行的时间
}task_t;





//任务列表，包含所有需要调度的任务
static task_t scheduler_task[] =
{
	{led_proc,1,0},		//LED任务，每隔1ms执行一次
	{key_proc,10,0},	//按键任务，每隔10ms执行一次
	{lcd_proc,100,0},	//LCD任务，每隔100ms执行一次
	{uart_proc,10,0},	//串口任务，每隔10ms执行一次
	{adc_proc,100,0},	//ADC任务，每隔100ms执行一次
};




void scheduler_init(void)  //调度器初始化函数，计算任务数量
{	
	//计算任务数量
	task_num = sizeof(scheduler_task)/sizeof(task_t);
}


void scheduler_run(void)  //调度器运行函数，负责执行任务列表中的任务
{
	for(uint16_t i = 0;i < task_num;i++)
	{
		uint32_t now_time = HAL_GetTick();
		if(now_time >= scheduler_task[i].rate_ms + scheduler_task[i].last_run)
		{
			scheduler_task[i].last_run = now_time;
			scheduler_task[i].task_func();
		}
	}
}











