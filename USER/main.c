#include "delay.h"
#include "rcc.h"
#include "timer.h"
#include "KEY.h"
#include "digitaltube.h"
#include "stm32f10x.h"
u8 count_s=0;
u8 count_10s=0;
u8 count_min=0;
u8 count_10min=0;


u16 Go_Km=0;

u8 Go_Km_1=0;
u8 Go_Km_2=0;
u8 Go_Km_3=0;
u8 Go_Km_4=0;

u16 Cost_RMB=0;			//单位角
u16 Go_Cost=0;
u16 Stop_Cost=0;

u8 Cost_1=0;
u8 Cost_2=0;
u8 Cost_3=0;
u8 Cost_4=0;

u8 Stop_s=0;
u8 Stop_10s=0;
u8 Stop_min=0;
u8 Stop_10min=0;
u8 Speed=1;					//1km/min=60km/h

u16 Stop_Time_count=0;
u16 Stop_Time_Now=0;
u16 Go_Time=0;

u16 Now_Time=0;
u16 Last_Time=0;
u16 Stage_Time=0;
u8 Stop_flag=0;

int main(void)
{	
	RCCCLOCK_Init();						//时钟初始化，选择内部HSI作为系统时钟源，二分频同时二倍频
	TIM2_Int_Init(499, 799);				//100ms的定时
	DigitalTube_Init ();

	KEY_Init();
	while(1)
	{	 


			if(Km==0)//显示行驶里程
			{						
				Go_Km_1=Go_Km/1000;
				Go_Km_2=Go_Km/100-Go_Km_1*10;
				Go_Km_3=Go_Km/10-Go_Km_1*100-Go_Km_2*10;
				Go_Km_4=Go_Km-Go_Km_1*1000-Go_Km_2*100-Go_Km_3*10;
				
				DigitalTube_DispBit (Go_Km_1, 1, 0);							//最高位显示0
				DigitalTube_DispBit (Go_Km_2, 2, 0);		//次高位显示分钟，带小数点的显示
				DigitalTube_DispBit (Go_Km_3+10, 3, 0);			//显示多少十秒
				DigitalTube_DispBit (Go_Km_4, 4, 0);			//显示个位多少秒			
			}
			
			if(Stop_Time==0)		//显示停车时间
			{
			
				Stop_10min=Stop_Time_count/600;
				Stop_min=Stop_Time_count/60-Stop_10min*10;
				Stop_10s=(Stop_Time_count-(Stop_min+Stop_10min*10)*60)/10;
				Stop_s=Stop_Time_count-(Stop_min+Stop_10min*10)*60-Stop_10s*10;
				
				DigitalTube_DispBit (Stop_10min, 1, 0);							//最高位显示0
				DigitalTube_DispBit (Stop_min+10, 2, 0);		//次高位显示分钟，带小数点的显示
				DigitalTube_DispBit (Stop_10s, 3, 0);			//显示多少十秒
				DigitalTube_DispBit (Stop_s, 4, 0);			//显示个位多少秒

			}
			
			if(Cost==0)//显示计费值
			{
				/*****************行驶计费*************/
				if(Go_Km<10)
					Go_Cost=30;
				if(Go_Km>=10&&Go_Km<15)
					Go_Cost=40;
				if(Go_Km>=15&&Go_Km<20)
					Go_Cost=50;
				if(Go_Km>=20)
					Go_Cost=60+Go_Km/5*7;
				/*****************行驶计费*************/
				
				
				/*****************停车计费*************/
				Stop_Cost=Stop_Time_count/36;
				/*****************停车计费*************/
				
				
				Cost_RMB=(Go_Cost+Stop_Cost);							//总费用
				
				/*****************费用数码管位变量转换*************/
				Cost_1=Cost_RMB/1000;
				Cost_2=Cost_RMB/100-Cost_1*10;
				Cost_3=Cost_RMB/10-Cost_1*100-Cost_2*10;
				Cost_4=Cost_RMB-Cost_1*1000-Cost_2*100-Cost_3*10;
				/*****************费用数码管位变量转换*************/
				
				/*****************费用数码管显示*************/	
				DigitalTube_DispBit (Cost_1, 1, 0);							//最高位显示0
				DigitalTube_DispBit (Cost_2, 2, 0);		//次高位显示分钟，带小数点的显示
				DigitalTube_DispBit (Cost_3+10, 3, 0);			//显示多少十秒
				DigitalTube_DispBit (Cost_4, 4, 0);			//显示个位多少秒
				/*****************费用数码管显示*************/
				
			}

			if(Car_State==1)//启动/停车判断		按下启动，不按进入程序为停车
			{
				
				if(Stop_flag==0)	//Stop_flag==0代表此次停车
				{	
					Stop_Time_Now=Stop_Time_count;
					Last_Time=(count_10min*10+count_min)*60+count_10s*10+count_s;//记录停车时的时间
					Stop_flag=1;					//持续停车就不记录停车时的时间了
				}
				
				Now_Time=(count_10min*10+count_min)*60+count_10s*10+count_s;//记录当前的时间
				Stage_Time=Now_Time-Last_Time;												//记录此次停车时的总时间
				Stop_Time_count=Stop_Time_Now+Stage_Time;						//计算总停车时长
			}	
			else
			{
				Go_Time=(count_10min*10+count_min)*60+count_10s*10+count_s-Stop_Time_count;//记录当前行驶的时间	
				Go_Km=Go_Time/6;
				Stop_flag=0;					//Stop_flag=0代表此次停车结束
			}			
		delay_ms(10);			
		}
	}


