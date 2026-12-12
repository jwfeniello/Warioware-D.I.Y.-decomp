/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWorkerStorageSlots main_02022f34_usa_ast
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;

void InitWorkerStorageSlots(void *arg0)
{
  s32 var_r3;
  void *temp_r1;
  var_r3 = 0;
  *((s32 *) (((u8 *) arg0) + 0xF1C)) = 0;
  do
  {
    temp_r1 = arg0 + (var_r3 * 4);
    *((s32 *) (((u8 *) temp_r1) + 0xF20)) = 3;
    var_r3 += 1;
  }
  while (var_r3 < 0x10);
  *((s8 *) (((u8 *) arg0) + 0xF60)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF61)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF62)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF63)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF64)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF65)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF66)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF67)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF68)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF69)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF6A)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF6B)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xF70)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xF74)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF6C)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xF6D)) = 0;
  *((Copy2 *) (((u8 *) arg0) + 0xf78)) = *((const Copy2 *) (((u8 *) (&gNoCallback)) + 0x0));
  *((s32 *) (((u8 *) arg0) + 0xF80)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFC6)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFC7)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFC8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFCC)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFD0)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFD4)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFD8)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFDC)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFDD)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFDE)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFE0)) = 4;
  *((s32 *) (((u8 *) arg0) + 0xFE4)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFE8)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFE9)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFF0)) = 0;
  *((s8 *) (((u8 *) arg0) + 0xFF4)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFF8)) = 0;
  *((s32 *) (((u8 *) arg0) + 0xFFC)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1000)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1004)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1008)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x100C)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1010)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1014)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1028)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x102C)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1030)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x1034)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1038)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x103C)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x1040)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x1041)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x1044)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x1048)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x1049)) = 0;
  *((s32 *) (((u8 *) arg0) + 0x104C)) = 0;
}

