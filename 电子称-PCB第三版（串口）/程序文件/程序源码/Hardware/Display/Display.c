#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "../Hardware/OLED/OLED.h"
#include "../Hardware/HX711/HX711.h"
#include "../Hardware/Key/Key.h"
#include "../Hardware/Display/Display.h"
#include "../Hardware/Buzzer/Buzzer.h"
#include "../Hardware/Serial/Serial.h"

/**
	*静态界面显示
	**/
	
void Static_Display(void)
{
	
	OLED_ShowChinese(1,4,0);
	OLED_ShowChinese(1,5,1);
	OLED_ShowChinese(1,6,2);   //电子称
	
	OLED_ShowChinese(2,1,7);
	OLED_ShowChinese(2,2,8);
	OLED_ShowChinese(2,3,9);   //重量：
	
	OLED_ShowChinese(3,1,3);
	OLED_ShowChinese(3,2,4);
	OLED_ShowChinese(3,3,9); 
	OLED_ShowChinese(3,6,10);
	OLED_ShowString(3,13,"/Kg");  //单价：  元/Kg
	
	OLED_ShowChinese(4,1,5);
	OLED_ShowChinese(4,2,6);
	OLED_ShowChinese(4,3,9);  
	OLED_ShowChinese(4,7,10);  //总价： 元

}


/*变量模块（重量）*/
uint32_t Weight_Maopi;   
uint8_t KeyNum = 0;
float Weight = 0;    //重量
float Net_Weight = 0;   //净重
float Tare_Weight = 0;   //毛重
uint16_t Peel_Flag = 0;     //去皮标志位 如果去皮按键按下标志位置1，复位键按下时标志位置0
uint16_t Weight_Thresold = 4500;  //重量阈值
/**
	*重量显示函数
	**/

void Weight_Dispaly(void)
{
	KeyNum = Key_GetNum();   //读取按键值
	
	Weight = Get_Weight();   //获取重量
	
	if(Weight > Weight_Thresold) Buzzer_ON();   //超过阈值触发蜂鸣器
	else Buzzer_OFF();
	
	if(KeyNum == 12)   //去皮键位按下
	{
		KeyNum = 0xFF;
		Peel_Flag = 1;     //标志位置1
		Tare_Weight = Weight;   //获取毛重
	}
	
	if(Peel_Flag == 0)  //去皮标志按键未按下，显示初始重量
	{
		OLED_ShowSignedNum(2,6,Weight,5);    //小数点前重量
		OLED_ShowString(2,12,".");  //小数点
		OLED_ShowNum(2,13,((uint32_t)(Weight * 10)%10),1);
	}
	
	if(Peel_Flag == 1)   //去皮键按下，显示去皮后的重量
	{
		Net_Weight = Weight - Tare_Weight;   //净重计算公式 净重 = 实时重量 - 毛重；
		OLED_ShowSignedNum(2,6,Net_Weight,5);    //显示净重
		OLED_ShowString(2,12,".");  //小数点
		OLED_ShowNum(2,13,((uint32_t)(Net_Weight * 10)%10),1);
	}
	
	OLED_ShowString(2,14,"g");   //单位显示
}


/**价格变量部分**/
uint8_t TenNum = 0;   //十位
uint8_t UnitNum = 0;   //个位
float First_Decimalplace = 0;   //小数点第一位
float Second_Decimalplace = 0;   //小数点第二位
float Unitprice = 0;     //单价
uint16_t Price_Flag = 0;   //价格标志位
float TotalPrice = 0.0f;   //总价
uint16_t TotalPrice_Flag = 0;  //总价标志位
uint16_t UnitPrice_Flag = 0;   //单价标志位
uint8_t TotalHundredNum = 0;   //总价百位
uint8_t TotalTenNum = 0;   //总价十位
uint8_t TotalUnitNum = 0;   //总价个位
uint8_t TotalFirst_Decimalplace = 0;   //总价小数点后一位
uint8_t TotalSecond_Decimalplace = 0;   //总价小数点后二位
uint16_t End_Flag = 0;   //结束标志位

/**
	*总价获取函数
	**/

void Price(void)
{
	KeyNum = Key_GetNum();   //获取按键值
	
	if(KeyNum == 13)   //单价输入按键按下，进入单价输入模块
	{
		Delay_ms(200);
		UnitPrice_Flag = 1;
	}
	
	if(UnitPrice_Flag == 0)   //如果单价未输入，默认单价为00.00元/Kg
	{
		OLED_ShowString(3,6,"00.00");
	}
	if(UnitPrice_Flag == 1)   //单价标志位置一，进入单价输入部分
	{
		
		UnitPrice_Display();
	}
	

	if(TotalPrice_Flag == 0)   //默认总价为000.00元
	{
		OLED_ShowString(4,6,"000.00");
	}
	if(TotalPrice_Flag == 1)   //如果总价标志位置一，开始计算总价
	{
		/*计算总价*/
		TotalPrice = (Unitprice * (float)Net_Weight / 1000.00f) ;    //总价 = 单价 * 净重;
		TotalPrice_Display();    //总价显示函数	
	}
	
	while(End_Flag)
	{
		KeyNum = Key_GetNum();   //获取按键值
		if(KeyNum == 15)
		{
			UnitPrice_Flag = 0;
			TotalPrice_Flag = 0;
			End_Flag = 0;   //按下复位标志位，重新开始下一轮
		}
	}
}

/**
	*单价显示函数（单价格式：00.00元/kg）
	**/

void UnitPrice_Display(void)
{
	uint16_t Temp_Flag = 1;   //循环标志位
	KeyNum = 0xFF;
	while(Temp_Flag == 1)
	{
		KeyNum = Key_GetNum();   //读取按键值
		
		if(Price_Flag == 0)   //如果单价尚未输入，默认单价行显示"00.00"
		{
			OLED_ShowString(3,6,"00.00");
			Price_Flag++;   //下一次输入单价值
		}
		
		if(KeyNum < 10)    //确保按键按下0-9数据
		{
			/*获取单价的十位数据，并显示*/
			if(Price_Flag == 1)
			{
				TenNum = KeyNum;   //存储十位数据
				OLED_ShowNum(3,6,TenNum,1);   //显示十位数据
			}
			if(Price_Flag == 2)
			{
				UnitNum = KeyNum;    //存储个位数据
				OLED_ShowNum(3,7,UnitNum,1);    //显示个位数据
			}
			if(Price_Flag == 3)
			{
				First_Decimalplace = KeyNum;   //储存小数后一位
				OLED_ShowNum(3,9,First_Decimalplace,1);   //显示小数后一位
			}
			if(Price_Flag == 4)
			{
				Second_Decimalplace = KeyNum;   //储存小数第二位
				OLED_ShowNum(3,10,Second_Decimalplace,1);   //显示小数第二位
			}
			Price_Flag++; //为下次数据做准备
			KeyNum = 0xFF;   //按键清除
			Delay_ms(200);   //延时防止重复记数
		}
		
		if(KeyNum == 14)    //如果按下清除键，清除当前单价需要重新输入单价
		{
			KeyNum = 0xFF;
			Price_Flag = 0;   //标志位清零，重新输入单价
		}
		
		if(KeyNum == 13)	
		{
			Delay_ms(200);   //延时防止重复记数
			KeyNum = 0xFF;
			Temp_Flag = 0;   //清除循环标志位，退出单价输入
			Price_Flag = 0;   //等待下一次重新输入单价，标志位清零
			/*计算单价*/
			Unitprice = TenNum * 10 + UnitNum + First_Decimalplace * 0.1f + Second_Decimalplace * 0.01f;
			TotalPrice_Flag = 1;   //总价标志位置一，下一步计算总价
		}
			
	}
}


/**
	*总价显示函数
	**/

void TotalPrice_Display(void)
{
	TotalHundredNum = (uint32_t)TotalPrice / 100 ;    //显示总价的百位数据
	OLED_ShowNum(4,6,TotalHundredNum,1);
	
	TotalTenNum = ((uint32_t)TotalPrice % 100) / 10 ;  //显示总价的十位数据
	OLED_ShowNum(4,7,TotalTenNum,1);
	
	TotalUnitNum = ((uint32_t)TotalPrice % 10);      //显示总价的个位数据
	OLED_ShowNum(4,8,TotalUnitNum,1);
	
	TotalFirst_Decimalplace = ((uint32_t)(TotalPrice * 10)) % 10;    //显示小数点后一位数据
	OLED_ShowNum(4,10,TotalFirst_Decimalplace,1);
	
	TotalSecond_Decimalplace = ((uint32_t)(TotalPrice * 100)) % 10;    //显示小数点后二位数据
	OLED_ShowNum(4,11,TotalSecond_Decimalplace,1);
	
	End_Flag = 1;   //总价显示完成，结束标志位置1
}


/***字符串定义***/
char String[] = "jvijsdnvjksv";

/**
	*串口处理函数
	**/
void Serial_Handle(void)
{
	OLED_ShowString(1,1,"Serial");
	/**获取按键值**/
	KeyNum =Key_GetNum();
	if(KeyNum == 10)
	{
		KeyNum = 0;
		Serial_SendString(String);	
	}
	if(Serial_GetRxFlag()==1)
	{
		OLED_ShowNum(2,1,Serial_GetRxData(),5);
	}
	
}


/**
	*初始化函数
	**/

void Init(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	HX711_Init();   //HX711初始化
	Key_Init();     //按键初始化	
	Buzzer_Init();   //蜂鸣器初始化
	Serial_Init();    //串口初始化
}



