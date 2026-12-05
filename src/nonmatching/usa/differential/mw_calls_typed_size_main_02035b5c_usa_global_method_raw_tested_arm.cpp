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
typedef signed char schar;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code(...);
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define LZCOUNT(x) __clz((u32)(x))
#define SUB84(a,n) ((u32)((u64)(a)>>(8*(n))))
#define CONCAT31(a,b) (((u32)(a)<<8)|(u8)(b))
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern "C" u8 target_020c1ad8[];
extern "C" void target_0200136c(...);
extern "C" void target_02007a58(...);
extern "C" void target_02091f04(...);
extern "C" void target_02091fa4(...);
extern "C" void target_02092014(...);
extern "C" void target_02092154(...);
extern "C" void target_0209216c(...);
extern "C" void target_020921d0(...);
extern "C" void target_02092210(...);
extern "C" void target_02092228(...);
extern "C" void target_0209228c(...);
extern "C" void target_02093e28(...);

struct Object_020c1acc {
    void method_0200136c();
};
extern "C" Object_020c1acc target_020c1acc;
struct Object_021a0a9c {
    void method_02007a58(s32, s32);
};
extern "C" Object_021a0a9c target_021a0a9c;
struct Object_021a0aa8 {
    void method_02007a58(s32, s32);
};
extern "C" Object_021a0aa8 target_021a0aa8;
struct Object_021a0ab4 {
    void method_02007a58(s32, s32);
};
extern "C" Object_021a0ab4 target_021a0ab4;
extern "C" void main_02035b5c_usa_global_method_raw(void)

{
  int iVar1;
  ushort uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  target_020c1acc.method_0200136c();
  target_021a0a9c.method_02007a58((s32)((undefined *)((u32)target_020c1ad8)), (s32)(0));
  target_021a0aa8.method_02007a58((s32)((undefined *)((u32)target_020c1ad8)), (s32)(0));
  target_021a0ab4.method_02007a58((s32)((undefined *)((u32)target_020c1ad8)), (s32)(0));
  uVar5 = 0;
  do {
    uVar2 = *(ushort *)((*(s32 *)((&target_021a0a9c)+0x4)) + uVar5 * 2);
    uVar8 = (uint)uVar2;
    if (uVar5 == 0) {
      uVar3 = 0xf;
      uVar4 = 0xf;
      uVar8 = 0xf;
    }
    else {
      uVar3 = uVar8 & 0x1f;
      uVar4 = (int)uVar8 >> 5 & 0x1f;
      uVar8 = (int)uVar8 >> 10 & 0x1f;
    }
    uVar6 = 1;
    do {
      uVar7 = (uint)*(ushort *)((*(s32 *)((&target_021a0a9c)+0x4)) + uVar6 * 2);
      iVar1 = uVar6 * 0x20;
      uVar6 = uVar6 + 1;
      *(ushort *)(iVar1 + (*(s32 *)((&target_021a0a9c)+0x4)) + uVar5 * 2) =
           (ushort)(uVar3 * 5 + (uVar7 & 0x1f) * 3 >> 3) & 0x1f |
           (ushort)((uVar4 * 5 + ((int)uVar7 >> 5 & 0x1fU) * 3 >> 3 & 0x1f) << 5) |
           (ushort)((uVar8 * 5 + ((int)uVar7 >> 10 & 0x1fU) * 3 >> 3 & 0x1f) << 10);
      *(ushort *)(iVar1 + (*(s32 *)((&target_021a0aa8)+0x4)) + uVar5 * 2) = uVar2;
      *(ushort *)(iVar1 + (*(s32 *)((&target_021a0ab4)+0x4)) + uVar5 * 2) = uVar2;
    } while (uVar6 < 0x10);
    uVar5 = uVar5 + 1;
  } while (uVar5 < 0x10);
  target_02093e28((*(s32 *)((&target_021a0a9c)+0x4)),0x200);
  target_02093e28((*(s32 *)((&target_021a0aa8)+0x4)),0x200);
  target_02093e28((*(s32 *)((&target_021a0ab4)+0x4)),0x200);
  target_02091f04();
  target_02091fa4((*(s32 *)((&target_021a0a9c)+0x4)),0x6000,0x200);
  target_02092014();
  target_02092154();
  target_0209216c((*(s32 *)((&target_021a0aa8)+0x4)),0x6000,0x200);
  target_020921d0();
  target_02092210();
  target_02092228((*(s32 *)((&target_021a0ab4)+0x4)),0,0x200);
  target_0209228c();
  return;
}

