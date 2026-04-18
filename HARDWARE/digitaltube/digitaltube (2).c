# include "digitaltube.h"
# include "key.h"
# include "stm32f10x_gpio.h"
int Tube_Code[] = 
{
	0xc0,0xf9,0xa4,0xb0,			//0、1、2、3
	0x99,0x92,0x82,0xf8,			//4、5、6、7
	0x80,0x90,									//8、9
	0x40,0x79,0x24,0x30,			//0.、1.、2.、3.
	0x19,0x12,0x02,0x78,			//4.、5.、6.、7.
	0x00,0x10									//8.、9.
};

void DigitalTube_Init (void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);																		// 使能PORTA时钟
	
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_All;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
 
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}


void DigitalTube_DispBit (int data, int add, int ShowPoint)
{
	GPIO_ResetBits (GPIOA, GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11);
	GPIO_Write (GPIOA, 0x7f);													// 清空数据
	
	PAout(add + 7) = 1;																		// 	8/9/10/11位选
	GPIOA->ODR = (GPIOA->ODR & 0xff00) | Tube_Code[data];	// 	PB低8位段选
	
	if (ShowPoint == 1)
	{
		GPIO_ResetBits (GPIOA, GPIO_Pin_7);
	}
	delay_ms(2);
}


void DISP_ZERO (void)
{
	GPIO_Write (GPIOA, 0x3f);
}
	

