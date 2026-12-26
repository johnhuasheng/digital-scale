#include "stm32f10x.h"                  // Device header
#include "../Hardware/Display/Display.h"
#include "../Hardware/HX711/HX711.h"
#include "../Hardware/OLED/OLED.h"

/*全局变量部分*/
extern uint16_t Peel_Flag;
extern uint8_t KeyNum;

int main(void)
{

	Init();              //模块初始化
	Static_Display();    //静态显示界面
	
	while (1)
	{
//	 OLED_ShowNum(1,1,HX711_Read(),8);    //用已知重量测出相应数据 用于校准
		Weight_Dispaly();  //重量显示
		Price();           //价格显示
//		Serial_Handle();    //串口接受数据
	}
}
