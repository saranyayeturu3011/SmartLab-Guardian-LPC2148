//lcd.h
#include "types.h"

void WriteLCD(u8 byte);
void CmdLCD(u8 cmd);
void CharLCD(u8 asciival);
void InitLCD(void);
void StrLCD(s8 *);
void U32LCD(u32);
void S32LCD(s32);
void F32LCD(f32,u8 nDp);
void BuildCGRAM(u8 *p,u8 Bytes);
