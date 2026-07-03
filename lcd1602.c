#include "public.h"
#include "lcd1602.h"
#include <intrins.h>
#include <STDIO.H>
void lcd1602_wait_busy(void);
void delayu(u16 x)
{
    while(x--);
}
//=============================================
/**
 * @brief LCD1602 Write Command
 * 
 * @param cmd 
 */
void lcd1602_write_cmd(u8 cmd)
{
    LCD1602_RS = 0;         //Select COMMAND Register
    LCD1602_RW = 0;         //Write
    LCD1602_E = 1;          //prepare
    _nop_();
    LCD1602_DATAPORT = cmd; //prepare cmd
    _nop_();
    LCD1602_E = 0;          //Write
    lcd1602_wait_busy();    //等待命令执行完成
}
//=============================================


//=============================================
/**
 * @brief LCD1602 Write data
 * 
 * @param value 8bit data
 */
void lcd1602_write_data(u8 value)
{
    LCD1602_RS = 1;             //Select DATA Regvalue
    LCD1602_RW = 0;             //Select Write operation
    LCD1602_E = 1;              //Prepare write
    _nop_();
    LCD1602_DATAPORT = value;   //Set Data
    _nop_();
    LCD1602_E = 0;              //Write
    lcd1602_wait_busy();       //等待数据写入完成
}
//===================================
void lcd1602_clear_display(void)
{
    lcd1602_write_cmd(0x01); 
}
//=============================================
/**
 * @brief read state,
 * 
 * @param state 
 */
u8 lcd1602_read_state()
{
    u8 state;
    LCD1602_RS = 0;             //Select COMMAND Register
    LCD1602_RW = 1;             //Select Read Operation
    LCD1602_E = 1;              // prepare Read
    _nop_();
    state = LCD1602_DATAPORT;  //read
    _nop_();
    LCD1602_E = 0;
    return state;
}
//===========================================================
/**
 * @brief control LCD1602 display function on/off
 *          控制LCD1602显示功能开关
 * 
 * @param Display 1:ON; 0:OFF 显示开关
 * @param Cursor  1:ON; 0:OFF 光标显示开关
 * @param Blink   1:ON; 0:OFF 闪烁开关
 */
void lcd1602_display_on_off(bit Display, bit Cursor, bit Blink)
{
    u8 cmd = 0x08;
    cmd = cmd | ((u8)Display<<2) | ((u8)Cursor<<1) | (u8)Blink;
    lcd1602_write_cmd(cmd);
    delayu(50);
}

//============================================================
/**
 * @brief Entry mode set
 * 
 * @param I_D   1: AC increase   0: AC decrease 写入后AC自增/自减
 * @param Shift 1: enable        0:disable      移动？
 */
void lcd1602_entry_mode(bit I_D, bit Shift)
{
    u8 cmd = 0x04;
    cmd = cmd | ((u8)I_D<<1) | ((u8)Shift);
    lcd1602_write_cmd(cmd);
    delayu(40);
}
//==================================================
/**                                                
 * @brief 光标或显示移位                             
 *        仅移动光标时AC变化，光标和显示一起移动AC不变 
 *
 * 
 * @param s_c 0:仅移动光标   1:光标和显示一起移动
 * @param r_l 0:左              1:右
 */
void lcd1602_cursor_or_display_shift(bit s_c, bit r_l)
{
    u8 cmd;
    cmd = 0x10 | ((u8)s_c<<3) | ((u8)r_l<<2);
    lcd1602_write_cmd(cmd);
}

//============================================================
void lcd1602_set_CGRAM_addr(u8 addr)
{
    addr |= 0x40;
    lcd1602_write_cmd(addr);
}

bit lcd1602_check_busy(void)
{
    return (lcd1602_read_state()&(0x80))>>7;
}
void lcd1602_wait_busy()
{
    while (lcd1602_check_busy());
}
//============================================================
/**
 * @brief 初始化LCD1602
 * 
 */
void lcd1602_init(void)
{
    delayu(15000);                           //上电后等待稳定
    lcd1602_write_cmd(0x38);                 //8 bit data interface, 2 line display, 5x7 dot matrix
    lcd1602_write_cmd(0x38);                 //重复发送，确保上电后识别成功
    lcd1602_write_cmd(0x38);                 //重复发送，确保上电后识别成功
    lcd1602_display_on_off(0, 0, 0);         //先关闭显示，防止初始化过程闪烁
    lcd1602_clear_display();                 //清屏
    lcd1602_entry_mode(1, 0);                //设置写入后地址自增，关闭移位
    lcd1602_display_on_off(1, 0, 0);         //显示开，光标关，闪烁关
}
//===================================
/**
 * @brief 光标复位内容不变
 * 
 */
void lcd1602_return_home(void)
{
    lcd1602_write_cmd(0x02);
}
//===================================
/**
 * @brief show 1 char
 * 
 * @param x line 0-1
 * @param y coloum, 0-40
 * 
 */
void lcd1602_show_char(bit x, u8 y, u8 character)
{
    u8 add; //DDRAM地址
    bit flag = 0; //地址有效标志，1有效，0无效
    if(y>=0 && y<=40)
    {
        add = 0X80 + x*0x40 + y;
        flag = 1;
    }
    if(y>40 && !x)
    {
        add = 0x80 + y - 40;
        flag = 1;
    }
    if(flag)
    {
        lcd1602_write_cmd(add); //写入DDRAM地址
        lcd1602_write_data(character);
    }
}
void lcd1602_show_char_without_addr(u8 value)
{
    lcd1602_write_data(value);
}
//==================================================
/**
 * @brief 显示一个字符串
 * 
 * @param x 行:0-1
 * @param y 列:0-40
 * @param str 字符串
 */
void lcd1602_show_str(bit x, u8 y, u8 *str)
{
    u8 i;
    for(i = 0; *str != '\0'; str++,i++)
    {
        lcd1602_show_char(x, y+i, *str);
    }
}
//=================================================
/**
 * @brief 在lcd1602上显示一个字符串
 * 
 * @param x 行 0-1
 * @param y 列 0-40
 * @param num 要显示的数字，算上小数点最多15个字符
 * @param dot 格式说明，保留小数点后几位，不进行四舍五入, %.nf
 */
void lcd1602_show_num(bit x, u8 y, float num, const char *dot)
{   
    u8 num2str[16];
    sprintf(num2str, dot, num);
    lcd1602_show_str(x, y, num2str);
}