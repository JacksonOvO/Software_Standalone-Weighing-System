#ifndef lcd_H
#define lcd_H
#include "stm32f10x.h"


#define LCD_PAGE_WORK						1
#define LCD_PAGE_SET_Vehicle		3
#define LCD_PAGE_SET_Sensor			4
#define LCD_PAGE_SET_Other			5
#define LCD_PAGE_SET_Bd					6
#define LCD_PAGE_SET_Language		7
#define LCD_PAGE_SET_VehicleInit	8


void lcd_setPage(u16 page);
void lcd_rxParse(u16 len,u8 *buf);

void lcd_SendProc(void);




#endif


