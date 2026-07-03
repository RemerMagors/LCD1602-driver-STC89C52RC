//============================================
//          ET2046驱动
//  接口                    说明    
//  XPT2046_CS       片选信号，低电平有效
//  XPT2046_DIN      串行数据输入，输入命令，高位在前
//  XPT2046_DCLK     数据时钟端
//  XPT2046_DOUT     数据输出端
//============================================
#include "xpt2046.h"
#include <INTRINS.H>
#define TEMP0   0
#define XP_Y    1
#define VBAT    2
#define XP_Z1   3
#define YN_Z2   4
#define YP_X    5
#define AUX     6
#define TEMP1   7

/**
 * @brief 释放总线
 * 
 */
void xpt2046_release(void)
{
    XPT2046_CS = 1;
    XPT2046_DCLK = 1;
    XPT2046_DIN = 1;
}
void xpt2046_hold(void)
{
    XPT2046_CS = 0;
    XPT2046_DIN = 0;
    XPT2046_DCLK = 0;
}
/**
 * @brief 由配置结构体生成命令
 * 
 * @param config 
 * @return u8 
 */
u8 xpt2046_BuildCmd(XPT2046_ConfigType* config)
{
    u8 cmd = 0x80; //起始位固定为1
    cmd |= (config->channel & 0x07) << 4;
    cmd |= (config->resolution) << 3;
    cmd |= (config->mode) << 2;
    cmd |= (config->power);
    return cmd;
}
/**
 * @brief 写入命令,转换的首帧
 * 
 * @param cmd 
 */
void xpt2046_write_cmd(u8 cmd)
{
    u8 i;
    for(i = 0; i < 8; i++)
    {
        XPT2046_DIN = cmd & (0x80 >> i);
        XPT2046_DCLK = 1;
        XPT2046_DCLK = 0;
    }
}
/**
 * @brief 12bit分辨率下的转换读值
 * 
 * @return u16 
 */
u16 xpt2046_read_value_12bit()
{
    u8 i;
    u16 value = 0;
    for(i = 0; i < 16; i++)
    {
        XPT2046_DCLK = 1;          // DOUT稳定，读取
        XPT2046_DCLK = 0;          // 下降沿 -> 下一位输出
        if(XPT2046_DOUT == 1)
        {
            value|=(0x8000)>>i;
        }
    }
    value >>= 4;
    return value;
}
/**
 * @brief 8bit下的转换读值
 * 
 * @return u8 
 */
u8 xpt2046_read_value_8bit()
{
    u8 i;
    u8 value = 0;
    for(i = 0; i < 8; i++)
    {
        XPT2046_DCLK = 1;          // DOUT稳定，读取
        XPT2046_DCLK = 0;          // 下降沿 -> 下一位输出
        if(XPT2046_DOUT == 1)
        {
            value |= (0x80 >> i);
        }
    }
    return value;
}
/**
 * @brief 转换一次
 * 
 * @param config 
 * @return u16 
 */
u16 xpt2046_convert(XPT2046_ConfigType* config)
{
    u16 value;
    u8 cmd = xpt2046_BuildCmd(config);
    xpt2046_hold();
    xpt2046_write_cmd(cmd);
    if (config->resolution) //8bit 
    {
        value = (u16)xpt2046_read_value_8bit();
    }
    else                    //12bit
        value = xpt2046_read_value_12bit();
    xpt2046_release();
    return value;
}
u16 xpt2046_read_12bit(u8 cmd)
{
    u8 i;
    u16 value = 0;
    XPT2046_DCLK = 0;
    XPT2046_CS = 0;
    _nop_();
    for(i = 0; i < 8; i++)
    {
        XPT2046_DIN  = cmd & ((0x80)>>i);
        XPT2046_DCLK = 1;
        XPT2046_DCLK = 0; 
    }
    for(i = 0; i < 16; i++)
    {
        XPT2046_DCLK = 1;
        XPT2046_DCLK = 0;
        if(XPT2046_DOUT == 1)
        {
            value |= (0x8000 >> i);
        }
    }
    value >>= 4;    // 低4位无效数据，右移得到12位有效值
    XPT2046_CS = 1;
    return value;
}