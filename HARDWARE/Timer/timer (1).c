#include "timer.h"
//通用定时器中断初始化
//arr：自动重装值。
//psc：时钟预分频数
//这里使用的是定时器2
extern u8 count_10s;
extern u8 count_s;
extern u8 count_min;
extern u8 count_10min;

void TIM2_Int_Init(u16 arr, u16 psc)   //配置TIMER2作为计时器
{
  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE); 						// 时钟使能
	
	// 定时器TIM2初始化
	TIM_TimeBaseStructure.TIM_Period = arr; 												// 设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler = psc; 											// 设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; 				// 设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  		// TIM向上计数模式
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure); 								// 根据指定的参数初始化TIMx的时间基数单位
 
	TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE); 											// 使能指定的TIM2中断,允许更新中断

	// 中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;  								// TIM2中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  			// 先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;  						// 从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 								// IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  																// 初始化NVIC寄存器

	TIM_Cmd(TIM2, ENABLE);  																				// 使能TIMx					 
}


// 定时器2中断服务程序0.1s中断
void TIM2_IRQHandler (void)  																		  // TIM2中断
{
		count_s++;										//定时器中断秒变量自加
		if(count_s>=10)
		{
				count_s=0;									//秒位归零
				count_10s++;								//如果超过了10秒，则10秒位进1
				if(count_10s>=6)						//如果达到了60秒
				{
					count_10s=0;							//10秒位归零
					count_min++;							//分钟位进1
				}
				if(count_min>=10)
				{
					count_min=0;
					count_10min++;
				}
		}
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);  									// 清除TIMx更新中断标志 
	}














