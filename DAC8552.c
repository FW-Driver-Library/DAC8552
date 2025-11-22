/*****************************************
*        DAC8552                         *
author:owen
time :2024.6.15
*                                        *
*****************************************/
#include <SN8F5708.H>
#include <stdio.h>
#include "DAC8552.h"
#include "delay.h"

#define uint8_t unsigned char 
#define uint16_t unsigned int  

//写寄存器宏定义

//Power_Dowm模式
#define No_impedance      0x00    //Normal Operation
#define Low_impedance     0x01    //output typically 1K欧姆 to GND
#define Midddle_impedance 0x02    //output typically 100K欧姆 to GND
#define High_impedance    0x03   

//通道
#define Channel_A 0x00  //通道A
#define Channel_B 0x04  //通道B

//负载
#define Load_No 0x00  
#define Load_A  0x10
#define Load_B  0x20
#define Load_AB 0x30

sbit SYNC = P4^5;
sbit SCK = P4^6;
sbit SDI = P4^7;

uint16_t Zero_Voltage_OutPut = No_impedance;
//uint16_t Zero_Voltage_OutPut = Low_impedance;
uint16_t Load_channel = Load_AB;

void spi_io_inital(void)  //模拟spi端口初始化
{
	//输出端口定义
	//P45=SYNC
	//P46=SCK
	//P47=SDI
	P4M |= 7<<5;
	P4UR &= ~(7<<5);
	
	//设置端口初始化电平
	SYNC = 1;
	SCK = 1;  //串行同步时钟的空闲状态为高电平
	SDI = 1;
}

void dac_send_0(void)//写入0函数
{
	SDI = 0;
	delay_us(1);
	SCK = 1;
	delay_us(1);
	SCK = 0;
	delay_us(1);
}
void dac_send_1(void)//写入1函数
{
	SDI = 1;
	delay_us(1);
	SCK = 1;
	delay_us(1);
	SCK = 0;
	delay_us(1);
}

/***************
* 名称：写入DA输出寄存器的数据
* 功能：D/A转换函数
* 参数：datasheet=输出的电压
        channel=通道
*
****************/
void dac_DA_convert(uint16_t datasheet,uint16_t channel)
{
	uint16_t i;
	uint8_t a,b,m;
	
	m=((Zero_Voltage_OutPut|channel)|Load_channel);//在此处设置参考电压、输出通道以及输出阻抗大小
	b = datasheet & 0x00ff;//取低八位
	a = datasheet >> 8;//取高8位
	SYNC = 1;
	SYNC = 0;
	
	for(i=0;i<8;i++)
	{
		if((m & 0x80) == 0)dac_send_0();
		else dac_send_1();
		m <<= 1;
	}
	
	for(i=0;i<8;i++)
	{
		if((a & 0x80) == 0)dac_send_0();
		else dac_send_1();
		a <<= 1;
	}
	
	for(i=0;i<8;i++)
	{
		if((b & 0x80) == 0)dac_send_0();
		else dac_send_1();
		b <<= 1;
	}
//	dac_delay1ms(20);
	delay_us(5);
	SYNC = 1;

}

