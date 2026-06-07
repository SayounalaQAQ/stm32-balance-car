#include "app_mpu6050.h"
#include "i2c.h"
#include "delay.h"
#include "task.h"
#include <math.h>
#include "qmath.h"

static float ax,ay,az;
static float tempareture;
static float gx,gy,gz;
static float yaw=0;
static float pitch=0;
static float roll=0;
		
static void reg_write(uint8_t RegAdr, uint8_t Data);
static uint8_t reg_read(uint8_t RegAdr);

void App_MPU6050_Init(void)
{
	//1.初始化i2c
	//1.1 初始化pb8\pb9  重映射
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_I2C1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_OD;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_8 | GPIO_Pin_9;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	//1.2 i2c
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1,ENABLE);
	I2C_InitTypeDef I2C_InitStruct={0};
	I2C_InitStruct.I2C_ClockSpeed=400000;
	I2C_InitStruct.I2C_Mode=I2C_Mode_I2C;
	I2C_InitStruct.I2C_DutyCycle=I2C_DutyCycle_2;
	I2C_Init(I2C1,&I2C_InitStruct);
	//2.配置寄存器
	reg_write(0x6B,0x80);
	Delay(100);
	reg_write(0x6B,0x00);
	reg_write(0x1B,0x18);
	reg_write(0x1C,0x00);
}

//更新数据
void App_MPU6050_Update(void)
{
	int16_t ACCEL_XOUT = (reg_read(0x3b)<<8)+(reg_read(0x3c));
	int16_t ACCEL_YOUT = (reg_read(0x3d)<<8)+(reg_read(0x3e));
	int16_t ACCEL_ZOUT = (reg_read(0x3f)<<8)+(reg_read(0x40));
	
	ax=ACCEL_XOUT*6.1035e-5;
	ay=ACCEL_YOUT*6.1035e-5;
	az=ACCEL_ZOUT*6.1035e-5;
	
	int16_t temp_out=(reg_read(0x41)<<8)+(reg_read(0x42));
	tempareture=temp_out / 333.87f + 21.0f;
	
	int16_t GYRO_XOUT = (reg_read(0x43)<<8)+(reg_read(0x44));
	int16_t GYRO_YOUT = (reg_read(0x45)<<8)+(reg_read(0x46));
	int16_t GYRO_ZOUT = (reg_read(0x47)<<8)+(reg_read(0x48));
	
	gx=GYRO_XOUT*6.1035e-2;
	gy=GYRO_YOUT*6.1035e-2;
	gz=GYRO_ZOUT*6.1035e-2;
}

//进程函数，计算欧拉角
void App_MPU6050_Proc(void)
{
	PERIODIC(5);
	App_MPU6050_Update();
	float yaw_g=yaw   + gz*0.005;
	float pitch_g=pitch + gx*0.005;
	float roll_g=roll  + gy*0.005;
	
	float pitch_a=qatan2(ay,az)/3.14159265*180.0;
	float roll_a=qatan2(ax,az)/3.14159265*180.0;
	//互补滤波
	yaw=yaw_g;
	pitch=0.95238*pitch_g+(1-0.95238)*pitch_a;
	roll=0.95238*roll_g+(1-0.95238)*roll_a;
} 

float App_MPU6050_GetAx(void)
{
	return ax;
}
float App_MPU6050_GetAy(void)
{
	return ay;
}
float App_MPU6050_GetAz(void)
{
	return az;
}

float App_MPU6050_GetTemp(void)
{
	return tempareture;
}

float App_MPU6050_GetGx(void)
{
	return gx;
}
float App_MPU6050_GetGy(void)
{
	return gy;
}
float App_MPU6050_GetGz(void)
{
	return gz;
}

float App_MPU6050_GetYaw(void)
{
	return yaw;
}
float App_MPU6050_GetPitch(void)
{
	return pitch;
}
float App_MPU6050_GetRoll(void)
{
	return roll;
}

//i2c读写功能
static void reg_write(uint8_t RegAdr, uint8_t Data)
{
	uint8_t WhiteArr[2]={RegAdr,Data};
	My_I2C_SendBytes(I2C1,0xD0,WhiteArr,2);
}
static uint8_t reg_read(uint8_t RegAdr)
{
	My_I2C_SendBytes(I2C1,0xD0,&RegAdr,1);
	uint8_t pBuffer;
	My_I2C_ReceiveBytes(I2C1,0xD1,&pBuffer,1);
	return pBuffer;
}
