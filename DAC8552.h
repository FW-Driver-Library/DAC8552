#ifndef	__DAC8552_H__
#define __DAC8552_H__


#define uint8_t unsigned char
#define uint16_t unsigned int
	//通道
#define Channel_A 0x00  //通道A
#define Channel_B 0x04  //通道B

void spi_io_inital(void);  //模拟spi端口初始化
void dac_delay1ms(uint16_t n);
void dac_send_0(void);//写入0函数
void dac_send_1(void);//写入1函数
void dac_DA_convert(uint16_t datasheet,uint16_t channel);
void dac_output_voltage(void);
	
#endif