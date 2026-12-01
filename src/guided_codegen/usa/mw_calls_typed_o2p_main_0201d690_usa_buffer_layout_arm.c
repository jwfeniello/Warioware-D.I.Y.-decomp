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

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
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
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern s32 * target_0201bf60();
extern s32 target_020188dc();
extern s32 target_02018be8();
extern s32 target_02018c2c();
extern s32 target_020199fc();
extern s32 target_02019c30();
extern s32 target_0201aaec();
extern s32 target_0201b138();
extern s32 target_0201b1b0();
extern s32 target_0201b250();
extern s32 target_0201b4fc();
extern s32 target_0201c684();
extern s32 target_0201d344();
extern s32 target_0201f358();
extern s32 target_02094b6c();
extern s32 target_02094b80();
extern u16 target_0201d3ec();
extern u16 target_0201d454();
extern u32 target_0201996c();
extern u32 target_0201d380();
extern u8 target_0201d360();
extern u8 target_020b76cc[];
extern u8 target_020b76d4[];
extern u8 target_020c0918[];
extern u8 target_020c0920[];
extern u8 target_021a2b34[];
extern void * target_020196a0();
extern void * target_0201eb90();
extern void target_0201856c();
extern void target_020186dc();
extern void target_02018744();
extern void target_02018774();
extern void target_020187e4();
extern void target_02018934();
extern void target_02018c00();
extern void target_02019b7c();
extern void target_02019e10();
extern void target_02019f64();
extern void target_0201a9a0();
extern void target_0201a9c4();
extern void target_0201ab54();
extern void target_0201aed4();
extern void target_0201b0d4();
extern void target_0201b298();
extern void target_0201b554();
extern void target_0201b79c();
extern void target_0201b9c4();
extern void target_0201bc50();
extern void target_0201bcfc();
extern void target_0201bd40();
extern void target_0201bd80();
extern void target_0201bde8();
extern void target_0201bfc8();
extern void target_0201c1dc();
extern void target_0201c338();
extern void target_0201c3ac();
extern void target_0201c3c8();
extern void target_0201c868();
extern void target_0201ce00();
extern void target_0201d00c();
extern void target_0201d7d0();
extern void target_0201dbf8();
extern void target_0201e4dc();

void main_0201d690_usa_buffer_layout(undefined *arg0)

{
  *(uint *)(arg0 + 0xe0) = (uint)(arg0 + 0x1f) & 0xffffffe0;
  u8 * p=(u8 *)(arg0 + 0xe4);
  *(uint *)(arg0 + 0x124) = (u32)(p + 31) & 0xffffffe0;
  return;
}
