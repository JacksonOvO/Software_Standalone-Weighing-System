#ifndef db_update_h
#define db_update_h

#include "stm32f10x.h"



u16 do_fileCrc16(u16 initValue,u8 *Array, u16 Len);
void db_Update_write(u32 addr,u8 *buf,u16 len);
u8 isMainUpdateSuccess(void);
void checkUpdataOtime(void);
void clearUpdataFlag(void);
u32 getSPIFlashFirstAddr(u32 addr);
void uart_UpdateProc(u16 len,u8 *buf);

#endif

