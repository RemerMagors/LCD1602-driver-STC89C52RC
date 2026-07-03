#ifndef __LCD1602_H_
#define __LCD1602_H_

#include "public.h"

//==========Interface============
#define LCD1602_DATAPORT P0
sbit LCD1602_RW = P2^5;
sbit LCD1602_RS = P2^6;
sbit LCD1602_E = P2^7;
//===============================

//============Functions=============
void lcd1602_init(void);
void lcd1602_clear_display(void);
void lcd1602_return_home(void);
u8   lcd1602_read_state();
void lcd1602_display_on_off(bit Display, bit Cursor, bit Blink);
void lcd1602_cursor_or_display_shift(bit s_c, bit r_l);
void lcd1602_set_CGRAM_addr(u8 addr);
void lcd1602_entry_mode(bit I_D, bit Shift);
void lcd1602_show_char(bit x, u8 y, u8 character);
void lcd1602_show_str(bit x, u8 y, u8 *str);
void lcd1602_show_num(bit x, u8 y, float num, const char *dot);

//===============================
#endif