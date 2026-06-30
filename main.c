#include "public.h"
#include "lcd1602.h"
char xaero = 0;
u16 time = 0;
void Timer0_mode_1_init(void);


void main()
{
    u8 star = '*';
    lcd1602_init();
    lcd1602_display_on_off(1, 0, 0);
    lcd1602_show_char(0,2,star);
    Timer0_mode_1_init();
    while(1)
    {

    }
}
void Timer0_mode_1_init(void) 
{   
    TMOD = 0X01; //工作方式1
    TH0 = 0x3C;
    TL0 = 0xB0;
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
void Timer0_interrupt_entry(void) interrupt 1
{   
    static count20 = 20;
    TH0 = 0X3C;
    TL0 = 0XB0;
    count20--;
    if(!count20)
    {
        count20 = 20;
        time++;
        lcd1602_show_num(1, 1, time);
    }   
}