# ifndef __DIGITALTUBE__H
# define __DIGITALTUBE__H
		
# include "stm32f10x.h"
# include "delay.h"

void DigitalTube_Init (void);
void DigitalTube_DispBit (int data, int add, int ShowPoint);
void DISP_ZERO (void);
void DISP_Bit (int data, int bit_num);

# endif
