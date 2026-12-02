/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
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
#define CONCAT11(a, b) (((u16)(u8)(a) << 8) | (u8)(b))
#define CONCAT22(a, b) (((u32)(u16)(a) << 16) | (u16)(b))
#define CONCAT44(a, b) (((u64)(u32)(a) << 32) | (u32)(b))
extern s32 target_0201e300();
extern s32 target_0201e430();
extern s32 target_0201e46c();
extern s32 target_0201e4a8();
extern s32 target_0201f358();
extern s32 target_0201f3d4();
extern s32 target_02022f04();
extern s32 target_02023130();
extern s32 target_0202324c();
extern s32 target_020261ac();
extern s32 target_020934dc();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern s32 target_0209dde0();
extern s32 target_0209e784();
extern s32 target_0209eabc();
extern s32 target_020a0924();
extern s32 target_020a0a8c();
extern u16 target_0201d3ec();
extern u16 target_0201d454();
extern u32 target_020b781c;
extern u32 target_020b7820;
extern u32 target_020b7824;
extern void *target_0201eb90();
extern void target_0201856c();
extern void target_02019f64();
extern void target_0201a9a0();
extern void target_0201a9c4();
extern void target_0201c3f8();
extern void target_0201d52c();
extern void target_0201d7d0();
extern void target_0201dbf8();
extern void target_0201e4dc();
extern void target_0201eab0();
extern void target_0201eb48();
extern void target_0201ebe0();
extern void target_0201edc4();
extern void target_0201eef0();
extern void target_0201ef1c();
extern void target_0201ef74();
extern void target_0201f248();
extern void target_0201f2f0();
extern void target_0201fc64();
extern void target_0201fea0();
extern void target_0201ff44();
extern void target_02020b8c();
extern void target_02022510();
extern void target_020225b4();
extern void target_02023280();
extern void target_02023970();
extern void target_02023ab0();
extern void target_02025334();
extern void target_02025da4();
extern void target_0202621c();
extern void target_020262cc();
extern void target_020956d8();

int main_0201e430_usa_table_scans(undefined *arg0)

{
  int iVar1;
  int iVar2;
  int iVar3;

  iVar3 = 0;
  iVar2 = *(int *)(arg0 + 0x2378);
  for (iVar3 = 0; iVar3 < 16; iVar3++) {
    int entry = *(int *)(arg0 + iVar3 * 4 + 0x237c);
    if (entry == 11)
      break;
    iVar2 = entry;
  }
  return iVar2;
}
