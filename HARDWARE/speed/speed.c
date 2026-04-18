#include "speed.h"
#include "stm32f10x.h"

extern float Now_Speed;
extern long count_ms;
extern long pp; 
void Speed_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStructure;
	
		RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_TIM1 ,ENABLE);//使能PA端口时钟
	
		/*PA0,PA12-> 左右脉冲输入 */
		GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; //
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; //50M时钟速度
		GPIO_Init(GPIOA, &GPIO_InitStructure);

}
void TIM1_Configuration(void) //只用一个外部脉冲端口
{
	TIM_TimeBaseInitTypeDef   TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
   //配置TIMER1作为计数器
  TIM_DeInit(TIM1);
  TIM_TimeBaseStructure.TIM_Period = 0x01;
	TIM_TimeBaseStructure.TIM_Prescaler = 0x00;
	TIM_TimeBaseStructure.TIM_ClockDivision = 0x0;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure); // Time base configuration

	TIM_ETRClockMode2Config(TIM1, TIM_ExtTRGPSC_OFF,TIM_ExtTRGPolarity_NonInverted, 0);
	
	TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE); 											// 使能指定的TIM1中断,允许更新中断
	
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;  								// TIM1中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;//先占优先级0级
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;  	   //从优先级0级
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

	NVIC_Init(&NVIC_InitStructure);
	
	TIM_SetCounter(TIM1,0);
	TIM_Cmd(TIM1, ENABLE);
}

void TIM2_Int_Init(u16 arr, u16 psc)   //配置TIMER3作为计时器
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



void TIM1_UP_IRQHandler (void)  																		  // TIM2中断
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)  						// 检查TIM2更新中断发生与否
	{
		Now_Speed=(float)((float)27837/(float)count_ms);
		count_ms=0;
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);  									// 清除TIMx更新中断标志 
	}
}
// 定时器2中断服务程序0.1s中断
void TIM2_IRQHandler (void)  																		  // TIM2中断
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)  						// 检查TIM2更新中断发生与否
	{
		count_ms++;
		if(count_ms>=10000)
		{
			count_ms=0;
			Now_Speed=0;
		}
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);  									// 清除TIMx更新中断标志 
	}
}
