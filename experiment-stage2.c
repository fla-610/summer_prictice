#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "ohos_init.h"
#include "cmsis_os2.h"
#include "Peripheral.h"
#include "hal_bsp_sht20.h"
#include "hal_bsp_log.h"
#include "hal_bsp_ap3216c.h"
#include "hal_bsp_ssd1306.h"
#include "nfc.h"
#include "iot_gpio.h"
#include "hi_io.h"
#include "iot_errno.h"
#include "iot_i2c.h"
#include "hi_i2c.h"
#include "hi_adc.h"

#include "hal_bsp_nfc.h"
#include "hal_bsp_log.h"

#include "config.h"
#include "mpu6050.h"

uint8_t displayBuff_0[20] = {0};
uint8_t displayBuff_1[20] = {0};
uint8_t displayBuff_2[20] = {0};
uint8_t displayBuff_3[20] = {0};

osSemaphoreId_t sem1;//定义信号量

float temperature = 0;//温度数据
float humidity = 0;//湿度数据

uint16_t ir = 0;//人体红外传感器
uint16_t als = 0;//接近传感器
uint16_t ps = 0;//光照强度传感器

hi_s16 mpu_dates[7];
hi_u8 mpu_ds[14] = {0}; 
hi_u8 mpu_ln = 14;

#define IoT_KEY2_GPIO_13        13

float Get_Voltage()
{
    unsigned int ret;
    unsigned short data;



    return (float)data * 1.8 * 4 / 4096.0;
}

static void Stage2_Task1(void)
{
    float Voltage;

    Peripheral_Init();//外设功能初始化
    hi_io_set_pull(IoT_KEY2_GPIO_13,HI_IO_PULL_UP);//上拉,让按键未按下时GPIO_13保持高电平状态

    SSD1306_CLS(); // 清屏
    SSD1306_ShowStr(0, 0, (uint8_t *)"QST OLED", 16);
    SSD1306_ShowStr(0, 3, (uint8_t *)"Stage2", 16);
    SSD1306_ON();
    usleep(100 * 1000);
    Mpu6050_Init();

    while(1){
	//释放sem1信号量
	
	//读取温湿度传感器
	
	//读取三合一传感器
	
	
	//ii读取初始化
	
	
	//iic信息采集
	
	
	
	//保存到对应列表
        
    }
}

static void Stage2_Task2(void)
{       
    sleep(3);
    SSD1306_CLS();//清屏
    while(1){
    
    //等待sem1信号量
    
    //温湿度
    
    
    /// 人体红外传感器 接近传感器 光照强度传感器
       
    }    
}

static void Stage2_Task3(void)
{
    uint8_t ndefLen = 0;//ndef包的长度
    uint8_t ndef_Header = 0;//ndef消息开始标志位-用不到

    uint8_t ssd[20]={0};
    uint8_t secret[20]={0};
    uint8_t Keep_Ssd_Flag = 0;
    uint8_t Keep_Sec_Flag = 0;
    uint8_t Keep_Ssd_long = 0;
    uint8_t Keep_Sec_long = 0;


    sleep(1);

    //NFC初始化
    if(nfc_Init() != true){
        printf("nfc_Init Failed\n");
    }
    
    // 读整个数据的包头部分，读出整个数据的长度
    
    
    
    // 加上头部字节
    
    
    //申请内存
    
    
    //获取NFC中的数据包
    
    
    //将数据包中以","为分割线标记记号
    
    
     //提取账号，密码长度
     
     
     //将账号存入数组
     
     
     //将密码存入数组


    printf("\n");

    printf("Keep_Ssd_Flag:%s\n",ssd);
    printf("Keep_Sec_Flag:%s\n",secret);
}


static void Experiment_Stage2(void)
{
    osThreadAttr_t attr;
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = 1024 * 4;

    attr.name = "Stage2_Task1";
    attr.priority = 25;
    if(osThreadNew((osThreadFunc_t)Stage2_Task1,NULL,&attr) == NULL){
        printf("Falied to create Stage2_Task1!\n");
    }

    attr.name = "Stage2_Task2";
    attr.priority = 25;
    if(osThreadNew((osThreadFunc_t)Stage2_Task2,NULL,&attr) == NULL){
        printf("Falied to create Stage2_Task2!\n");
    }

    attr.name = "Stage2_Task3";
    attr.priority = 25;
    if(osThreadNew((osThreadFunc_t)Stage2_Task3,NULL,&attr) == NULL){
        printf("Falied to create Stage2_Task3!\n");
    }

    sem1 = osSemaphoreNew(4,0,NULL);//创建信号量初始值为0，最大值为4
    if(sem1 == NULL){
        printf("Falied to create Semaphore1!\n");
    }
}

APP_FEATURE_INIT(Experiment_Stage2);