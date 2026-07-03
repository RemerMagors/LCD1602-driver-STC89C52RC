#include "public.h"
#include "lcd1602.h"
#include "xpt2046.h"
void Timer0_mode_2_init(void);
XPT2046_ConfigType AIN0;


void main()
{
    u16 adc_value = 0;
    u8 star = '*';
    AIN0.channel = XP_Y;    
    AIN0.power = 0;         // 低功耗模式
    AIN0.mode = 1;          // 单端模式
    AIN0.resolution = 0;    // 12位分辨率
    lcd1602_init();
    lcd1602_display_on_off(1, 0, 0);
    lcd1602_show_char(0, 2, star);
    lcd1602_show_num(0, 0, 0xfff, "%.0f");

    while(1)
    {
        adc_value = xpt2046_convert(&AIN0);
        lcd1602_show_num(1, 0, 5.0*adc_value/4096, "%.2f");
        Delay1ms();
    }
}
void Timer0_mode_2_init(void) 
{   
    TMOD = 0X02; //工作方式2
    TH0 = 0xF0;
    TL0 = 0xF0;
    EA = 1;
    ET0 = 1;
    TR0 = 1;
}
//void Timer0_interrupt_entry(void) interrupt 1
//{
//    static flag = 1;
//    static countSecond = 0;
//    TH0 = 0XB1;
//    TL0 = 0XE0;
//    countSecond++;
//    xaero++;
//    if(countSecond %5 == 0)
//    {   
//        flag++;
//        if(!((flag%30)/15))
//        {
//            lcd1602_cursor_or_display_shift(1,1);
//        }
//        else
//            lcd1602_cursor_or_display_shift(1,0);
//    }
//}