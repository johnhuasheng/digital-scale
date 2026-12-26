#include "stm32f10x.h"                  // Device header
#include "../Hardware/HX711/HX711.h"
#include "Delay.h"

/***********************************************/
/*HX711数据读取时序图*/
//时间轴:    t0     t1     t2     t3
//SCK:    低 → 上升沿 → 高 → 下降沿 → 低
//DOUT:    不稳定 → 稳定输出 → 稳定
//读取:           不可靠   →  可靠读取
//HX711在SCK上升沿输出数据
//MCU在SCK下降沿后（低电平期间）读取数据

/************************************************/
  
extern uint32_t Weight_Maopi;   //空载质量
float Weights=55.0f;  //写入已知重量
uint32_t Weights_100 = 7921700;    //写入测试数据

// SCK引脚控制（需要传入BitAction）
#define HX711_SCK(x)        GPIO_WriteBit(GPIOA, GPIO_Pin_0, ((x) != 0) ? Bit_SET : Bit_RESET)
// DOUT引脚读取
#define HX711_DOUT_READ()   GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1)

void HX711_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	 //使能PF端口时钟

	//HX711_SCK  时钟线初始化
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				 // 端口配置
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	GPIO_Init(GPIOA, &GPIO_InitStructure);					 //根据设定参数初始化GPIOB
	
	//HX711_DOUT，数据线输出初始化
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;//输入上拉
  GPIO_Init(GPIOA, &GPIO_InitStructure);  
	
	GPIO_SetBits(GPIOA,GPIO_Pin_0);					//初始化设置为0
	
	/*初始量获取部分*/
	Weight_Maopi = Get_Maopi();   //获取空载质量
}



//****************************************************
//读取HX711
//****************************************************
uint32_t HX711_Read(void)	//增益128
{
	unsigned long count = 0; 
	unsigned int i = 800; 
 
	HX711_SCK(0); 
	Delay_us(1);
  
  while(HX711_DOUT_READ() == 1) ;
	/*读取24位数据*/
	for(i=0;i<24;i++)
		{ 
			HX711_SCK(1);  //SCK上升沿将数据输出到DOUT引脚
			Delay_us(1);			
			count=count << 1;   //准备移位
			HX711_SCK(0); 
			Delay_us(1);
			
			if(HX711_DOUT_READ() == 1)  count++;	 //SCK为低电平时读取稳定数据
			
		} 
		
		// 第25个脉冲设置增益128
    HX711_SCK(1); 
    Delay_us(1);
    HX711_SCK(0);
    Delay_us(1);
		return count^0x800000;  
		/*最高位取反，其他位不变在HX71芯片中，count是一个32位的有符号整数，用于存储称重传感器的读数。
当count的最高位为1时，表示读数为负数，而HX711芯片不支持负数的读数。
因此，为了将负数转换为正数，需要将count的最高位取反，即将count与0x800000进行异或操作。
具体来说，0x800000的二进制表示为100000000000000000000000，与count进行异或操作后，
可以将count的最高位从1变为0，从而得到对应的正数读数。*/
		
}


/**
  *空载函数
	*作用：读取上电时传感器数据
	*返回空载质量
  */
uint32_t Get_Maopi(void)
{
	Weight_Maopi = HX711_Read();
	return 	Weight_Maopi;
} 

/**
  *重量函数
  *读取重量值
	*函数返回值：Weight_Shiwu实物重量
	**/
float Get_Weight(void)
{
	float HX711_Buffer = HX711_Read();   //读取载物重量
	float Weight_Shiwu;                  //物体实际重量
	
	if(HX711_Buffer > Weight_Maopi)			
	{
		Weight_Shiwu = HX711_Buffer - Weight_Maopi;				//获取实物的AD采样数值。
		Weight_Shiwu=((float)(Weight_Shiwu)*Weights/(float)(Weights_100 - Weight_Maopi));  //计算实物重量（根据100g对应AD值进行计算）
	}
	else
	{
		Weight_Shiwu = 0;
	}
	
	return Weight_Shiwu;  //返回实物值
}
