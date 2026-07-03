#ifndef __XPT2046_H_
#define __XPT2046_H_

#include "public.h"

sbit XPT2046_DIN  = P3^4;
sbit XPT2046_CS   = P3^5;
sbit XPT2046_DCLK = P3^6;
sbit XPT2046_DOUT = P3^7;

#define TEMP0   0
#define XP_Y    1
#define VBAT    2
#define XP_Z1   3
#define YN_Z2   4
#define YP_X    5
#define AUX     6
#define TEMP1   7

typedef struct{
    u8 channel;     //输入通道，0-TEMP0, 1-X+, 2-X-, 3-AIN3
    u8 resolution;  //分辨率，0-12bit, 1-8bit
    u8 mode;        //模式：1-单端，0-差分
    u8 power;       //功耗模式：0-低功耗，
    u8 delay_us;     //转换等待延时
}XPT2046_ConfigType;

// XPT2046参考电压(实测值)，用于电压换算
#define XPT2046_VREF  4.7f

u16 xpt2046_convert(XPT2046_ConfigType* config);
u16 xpt2046_read_12bit(u8 cmd);
u8 xpt2046_BuildCmd(XPT2046_ConfigType* config);

#endif