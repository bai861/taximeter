#include "rcc.h"
/*时钟初始化，选择内部HSI作为系统时钟源，二分频同时二倍频*/
void RCCCLOCK_Init(void)
{
	__IO uint32_t HSIstatue=0;
	
	//1 时钟复位
	RCC_DeInit();
	RCC_HSICmd(ENABLE);
	
	//2 HSI使能并等待HSI准备就绪
	HSIstatue = RCC->CR & RCC_CR_HSIRDY;
	
	if(HSIstatue==2)
	{
		//3 使能预取指、配置等待周期
		FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);
		FLASH_SetLatency(FLASH_Latency_2);
		
		//4 配置时钟来源和倍频系数,2倍频
		RCC_PLLConfig(RCC_PLLSource_HSI_Div2,RCC_PLLMul_2);	//  8/2*2=8M
		
		//5 使能PLL，等待PLL稳定
		RCC_PLLCmd(ENABLE);
		while(RCC_GetFlagStatus(RCC_FLAG_PLLRDY)==RESET);
		
		//6 选择系统时钟
		RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK);
		while(RCC_GetSYSCLKSource() != 0x08);	//确保PLLCLK为系统时钟
		
		//7 设置HCLK,PCLK1,PCLK2时钟
		RCC_HCLKConfig(RCC_SYSCLK_Div1);
		RCC_PCLK1Config(RCC_HCLK_Div2);
		RCC_PCLK2Config(RCC_HCLK_Div1);
	}
	else
	{
		//时钟配置不成功执行此处程序
	}
}



