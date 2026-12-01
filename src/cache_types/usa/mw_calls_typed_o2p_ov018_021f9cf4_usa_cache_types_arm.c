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
extern M2C_UNK ** target_02012908();
extern M2C_UNK ** target_02045da8();
extern M2C_UNK ** target_02046c20();
extern s32 target_01ff8024();
extern s32 target_02005b70();
extern s32 target_0200cd04();
extern s32 target_02012898();
extern s32 target_020b6384();
extern s32 target_021fa5a8();
extern s32 target_021fadf0();
extern s8 * target_0200c3cc();
extern u8 target_01ffe200[];
extern u8 target_020c0544[];
extern u8 target_020c165c[];
extern u8 target_021a2760[];
extern u8 target_02200504[];
extern u8 target_02207820[];
extern u8 target_02207dc4[];
extern u8 target_02208158[];
extern u8 target_02208258[];
extern u8 target_02208398[];
extern u8 target_02208598[];
extern u8 target_02208798[];
extern u8 target_02208ad8[];
extern u8 target_022094d8[];
extern u8 target_0220a244[];
extern u8 target_0220a69c[];
extern u8 target_0220a71c[];
extern u8 target_0220a79c[];
extern u8 target_0220a8a4[];
extern u8 target_0220a964[];
extern u8 target_0220ac1c[];
extern u8 target_0220ad1c[];
extern u8 target_0220ae9c[];
extern u8 target_0220b09c[];
extern u8 target_0220b29c[];
extern u8 target_0220b5dc[];
extern u8 target_0220c3dc[];
extern u8 target_0220c434[];
extern u8 target_0220c528[];
extern u8 target_0220c574[];
extern u8 target_0220c634[];
extern u8 target_0220c774[];
extern u8 target_0220c8f4[];
extern void * target_01ff81fc();
extern void * target_02008c44();
extern void * target_0200fe84();
extern void * target_0200feb4();
extern void * target_02011758();
extern void * target_0203553c();
extern void * target_021e0a34();
extern void target_02002878();
extern void target_02005ba4();
extern void target_02008c18();
extern void target_02008dec();
extern void target_0200ea20();
extern void target_0200f144();
extern void target_02011960();
extern void target_02038290();
extern void target_020387d4();
extern void target_02038880();
extern void target_020956d8();
extern void target_020b5f70();
extern void target_020b6020();
extern void target_021eeb3c();
extern void target_021f8604();
extern void target_021f8ac0();
extern void target_021f99f8();
extern void target_021f9d40();
extern void target_021f9f20();
extern void target_021fa018();

void ov018_021f9cf4_usa_cache_types(undefined *arg0, int arg1)
{
  int arg2;
  arg0[0x351a] = 0x18;
  arg0[0x351b] = 0;
  for (arg2 = 0; arg2 < ((int) ((uint) (((unsigned int)((byte) arg0[0x350f])) >> 2))); arg2 = arg2 + 1)
  {
    target_021f9d40(arg0, (arg2 * 0x114) + arg1, arg2);
  }

  return;
}
