/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadScriptTableAndCountEntries main_02034a4c_usa_table_scans
#define LoadFile target_02001304_a2
#define LoadTwoResources target_0200136c_a1
#define FreeHeapLocked target_0200274c_a1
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef signed char schar;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a, b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a, b)                                                         \
  (((((u32)(a) ^ (u32)(b)) & ((u32)(a) - (u32)(b) ^ (u32)(a))) >> 31) != 0)
#define SCARRY4(a, b)                                                          \
  (((((u32)(a) ^ (u32)(b)) ^ 0xffffffffu) &                                    \
    ((u32)(a) + (u32)(b) ^ (u32)(a))) >>                                       \
   31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a, n) ((u32)((u64)(a) >> (8 * (n))))
#define CONCAT31(a, b) (((u32)(a) << 8) | (u8)(b))
#define CONCAT11(a, b) (((u16)(u8)(a) << 8) | (u8)(b))
#define CONCAT22(a, b) (((u32)(u16)(a) << 16) | (u16)(b))
#define CONCAT44(a, b) (((u64)(u32)(a) << 32) | (u32)(b))
#define CONCAT12(a, b) (((u32)(u8)(a) << 16) | (u16)(b))
#define CONCAT13(a, b) (((u32)(u8)(a) << 24) | ((u32)(b) & 0xffffff))
#define CONCAT14(a, b) (((u64)(u8)(a) << 32) | (u32)(b))
#define SUB42(a, n) ((u16)((u32)(a) >> (8 * (n))))
struct Data_LoadScriptTableAndCountEntries_arg0 {
  u8 padding_0[4];
  void *field_4;
  u8 padding_8[200];
  u32 field_d0;
  u8 padding_d4[4];
  u32 field_d8;
};
extern s32 LoadFile(s32, s32);
extern s32 LoadTwoResources(s32);
extern s32 FreeHeapLocked(s32);
extern u8 target_020b7d94[];
extern u8 target_020c1474[];

void LoadScriptTableAndCountEntries(struct Data_LoadScriptTableAndCountEntries_arg0 *arg0)

{
  void *pvVar1;
  int iVar2;

  if (arg0->field_4 != (void *)0x0) {
    FreeHeapLocked((int)arg0->field_4);
    arg0->field_4 = (void *)0x0;
  }
  LoadTwoResources(((u32)target_020c1474));
  pvVar1 = (void *)LoadFile(
      *(int *)(&(*(u8 *)target_020b7d94) + arg0->field_d0 * 4), 0);
  arg0->field_4 = pvVar1;
  arg0->field_d8 = 0;
  for (;;) {
    iVar2 = *(int *)((int)arg0->field_4 + arg0->field_d8 * 0x44);
    if (iVar2 == 0 || iVar2 == 0x4a)
      break;
    ++arg0->field_d8;
  }
}
