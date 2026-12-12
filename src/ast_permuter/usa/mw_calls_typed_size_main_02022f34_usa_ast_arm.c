/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitWorkerStorageSlots main_02022f34_usa_ast
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;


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
  *((Copy2 *) (((u8 *) arg0) + 0xf78)) = *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0));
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



