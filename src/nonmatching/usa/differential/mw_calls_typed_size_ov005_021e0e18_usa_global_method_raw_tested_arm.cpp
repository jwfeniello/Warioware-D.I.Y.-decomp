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
extern "C" M2C_UNK * target_020263b8(...);
extern "C" s32 target_0201dc28(...);
extern "C" u8 target_0202649c(...);
extern "C" u8 target_020437b0(...);
extern "C" u8 target_0219f010[];
extern "C" u8 target_021a2b34[];
extern "C" u8 target_021a2b3c[];
extern "C" u8 target_021a2b90[];
extern "C" void target_0200620c(...);
extern "C" void target_021fb7d8(...);
extern "C" void target_021ffc6c(...);
extern "C" void target_02201128(...);
extern "C" void target_02201b84(...);
extern "C" void target_02201d80(...);

struct Object_020ca010 {
    void method_0200620c(s32, s32);
};
extern "C" Object_020ca010 target_020ca010;
extern "C" void ov005_021e0e18_usa_global_method_raw(undefined *arg0)

{
  uchar uVar1;
  undefined *arg0_00;
  int iVar2;
  
  target_02201128();
  iVar2 = 0;
  if (0 < *(int *)((*(s32 *)target_021a2b90) + 0x1da4)) {
    *(int *)((*(s32 *)target_021a2b90) + 0x1da4) = *(int *)((*(s32 *)target_021a2b90) + 0x1da4) + -1;
  }
  *(int *)(arg0 + 0x2534) = *(int *)(arg0 + 0x2534) + 1;
  *(undefined4 *)(arg0 + 0x28d1c) = 0;
  *(undefined4 *)(arg0 + 0x28d20) = 0;
  if (arg0[0x2530] == '\0') {
    do {
      if (arg0[iVar2 + 0x28d24] == '\0') {
        *(undefined1 *)(iVar2 * 0x14 + 0x21a0ae0) = 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < 8);
  }
  target_021fb7d8(arg0);
  target_020437b0(arg0 + 0x23e8);
  target_02201d80(arg0);
  target_021ffc6c(arg0);
  if (arg0[0x2551] != '\0') {
    arg0[0x4a24] = arg0[0x4a24] & 0x7f;
  }
  arg0[0x254d] = arg0[0x254e] == '\0';
  (**(code **)(*(int *)(arg0 + 0x38) + 0xc))
            (arg0 + 0x38,*(undefined4 *)(arg0 + *(int *)(*(int *)arg0 + -0xc) + 0x1c));
  target_02201b84(arg0);
  if ((*(s8 *)(target_021a2b3c+0x4)) == '\0') {
    iVar2 = target_0201dc28((*(u32 * *)target_021a2b34));
    arg0_00 = (unsigned char *)(target_020263b8());
    uVar1 = target_0202649c(arg0_00);
    (*(u8 *)(target_021a2b3c+0x5)) = (*(u8 *)(target_021a2b3c+0x5)) & 0x77 | (uVar1 == '\0' || iVar2 == 0) << 3 |
                   (uVar1 != '\0' && iVar2 != 0) << 7;
    target_020ca010.method_0200620c((s32)((*(s32 *)(target_0219f010+0xdc))), (s32)(0));
  }
  else {
    target_020ca010.method_0200620c((s32)(0), (s32)(0));
  }
  arg0[0x2530] = 0;
  return;
}

