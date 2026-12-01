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
extern M2C_UNK ** target_02002090();
extern M2C_UNK ** target_0200794c();
extern M2C_UNK ** target_0200dc94();
extern M2C_UNK ** target_0200dcd0();
extern M2C_UNK ** target_02011b80();
extern M2C_UNK ** target_02012908();
extern M2C_UNK ** target_02012b0c();
extern M2C_UNK ** target_02043f0c();
extern s32 * target_02034ca8();
extern s32 target_02005b70();
extern s32 target_02007eb0();
extern s32 target_0200cd04();
extern s32 target_02012898();
extern s32 target_020310a4();
extern s32 target_02031458();
extern s32 target_0203237c();
extern s32 target_02034e88();
extern s32 target_02037f5c();
extern s32 target_020b6384();
extern u32 target_020b7d60;
extern u32 target_020b7d94;
extern u32 target_020c0544;
extern u32 target_020c0588;
extern u32 target_020c0e58;
extern u32 target_020c0ea0;
extern u32 target_020c0efc;
extern u32 target_020c0f50;
extern u32 target_020c0f5c;
extern u32 target_020c0f68;
extern u32 target_020c1424;
extern u32 target_020c1474;
extern u32 target_020c1628;
extern u32 target_020c1998;
extern u32 target_020c19f8;
extern u32 target_020c1a68;
extern u32 target_021a0a6c;
extern u32 target_021a0ae4;
extern void * target_01ff81fc();
extern void * target_02005b54();
extern void * target_02008c44();
extern void * target_0200fe84();
extern void * target_0200feb4();
extern void * target_0201168c();
extern void * target_02011758();
extern void * target_02012a90();
extern void * target_020322c4();
extern void * target_020435b8();
extern void * target_0204364c();
extern void * target_02043d54();
extern void target_01ff81c4();
extern void target_01ff82f0();
extern void target_01ff8364();
extern void target_02001304();
extern void target_0200136c();
extern void target_02002730();
extern void target_0200274c();
extern void target_02002878();
extern void target_02007930();
extern void target_02007a08();
extern void target_02007a24();
extern void target_02007a58();
extern void target_02007c60();
extern void target_02008c18();
extern void target_02008dec();
extern void target_0200aa2c();
extern void target_0200ea20();
extern void target_0201683c();
extern void target_02016854();
extern void target_02016fac();
extern void target_02028464();
extern void target_02034e08();
extern void target_02034f8c();
extern void target_02035ad4();
extern void target_02043798();
extern void target_02044530();
extern void target_020b5f70();
extern void target_020b6020();


undefined *main_02033220_usa_ast(undefined *arg0)
{
  *((undefined4 *) arg0) = (u32) (&target_020c0efc);
  *((undefined4 *) (arg0 + 4)) = 0;
  *((undefined4 *) arg0) = (u32) (&target_020c0ea0);
  target_020b5f70((int) (arg0 + 0x18), 0xf, 0x118, target_020322c4, (u32) target_0203237c);
  target_02007930(arg0 + 0x1080);
  target_02007930(arg0 + 0x108c);
  target_020b5f70((int) (arg0 + 0x1098), 4, 8, target_02005b54, (u32) target_02005b70);
  target_02005b54(arg0 + 0x10b8);
  target_02005b54(arg0 + 0x10c0);
  target_02005b54(arg0 + 0x10c8);
  target_02005b54(arg0 + 0x10d0);
  target_02012a90(arg0 + 0x10ec);
  target_0201683c(arg0 + 0x116c);
  *((undefined4 *) (arg0 + 0xc)) = 0x18;
  *((undefined4 *) (arg0 + 0x10)) = 0;
  *((undefined4 *) (arg0 + 0x14)) = 0;
  *((undefined4 *) (arg0 + 0x10d8)) = 0;
  *((undefined4 *) (arg0 + 0x10dc)) = 0;
  *((undefined4 *) (arg0 + 0x10e0)) = 0;
  arg0[0x10e4] = 0;
  *((undefined4 *) (arg0 + 0x1178)) = 0;
  *((undefined4 *) (arg0 + 0x117c)) = 0;
  *((undefined2 *) (arg0 + 0x1180)) = 0xbc;
  *((undefined2 *) (arg0 + 0x1182)) = 0xbd;
  arg0[0x1184] = 1;
  return arg0;
}



