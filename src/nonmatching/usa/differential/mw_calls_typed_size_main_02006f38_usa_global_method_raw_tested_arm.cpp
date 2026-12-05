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
extern "C" s32 target_0200355c(...);
extern "C" s32 target_02007600(...);
extern "C" s32 target_020076b4(...);
extern "C" void target_02007780(...);
extern "C" void target_02092b9c(...);
extern "C" void target_02093be4(...);
extern "C" void target_02093c68(...);
extern "C" void target_02093df0(...);
extern "C" void target_02095568(...);

struct Object_0219f120 {
    void method_0200355c(s32, s32, s32);
    void method_02093df0(s32);
};
extern "C" Object_0219f120 target_0219f120;
extern "C" int main_02006f38_usa_global_method_raw(undefined *arg0,uint arg1,uint arg2)

{
  uint uVar1;
  int iVar2;
  uint arg2_00;
  
  if (arg0[0x10d0] == '\0') {
    return 0;
  }
  target_02093be4(arg0 + 0x10d4);
  uVar1 = arg1 & 0x7ff;
  if (uVar1 != 0) {
    target_0219f120.method_02093df0((s32)(0x800));
    iVar2 = target_02007600(arg0,(undefined *)((u32)(&target_0219f120)),arg1 & 0xfffff800,0x800);
    if (iVar2 == 0) {
      target_02093c68(arg0 + 0x10d4);
      return 0;
    }
    arg2_00 = uVar1;
    if (arg2 < uVar1) {
      arg2_00 = arg2;
    }
    target_02095568(0,(undefined *)(0x219f920 - uVar1),arg2_00);
    iVar2 = target_020076b4(arg0);
    if (iVar2 == 0) {
      target_02093c68(arg0 + 0x10d4);
      return 0;
    }
    target_02007780(arg0);
    target_0219f120.method_0200355c((s32)(arg1 & 0xfffff800), (s32)(0x800), (s32)(-1));
    target_02092b9c((ushort)*(undefined4 *)(arg0 + 0x10cc));
    arg2 = arg2 - arg2_00;
    arg1 = arg1 + arg2_00;
  }
  target_02095568(0,(undefined *)((u32)(&target_0219f120)),0x800);
  do {
    if (arg2 == 0) {
code_r0x02007170:
      target_02093c68(arg0 + 0x10d4);
      return 1;
    }
    if (arg2 < 0x800) {
      target_0219f120.method_02093df0((s32)(0x800));
      iVar2 = target_02007600(arg0,(undefined *)((u32)(&target_0219f120)),arg1,0x800);
      if (iVar2 == 0) {
        target_02093c68(arg0 + 0x10d4);
        return 0;
      }
      target_02095568(0,(undefined *)((u32)(&target_0219f120)),arg2);
      iVar2 = target_020076b4(arg0);
      if (iVar2 == 0) {
        target_02093c68(arg0 + 0x10d4);
        return 0;
      }
      target_02007780(arg0);
      target_0219f120.method_0200355c((s32)(arg1), (s32)(0x800), (s32)(-1));
      target_02092b9c((ushort)*(undefined4 *)(arg0 + 0x10cc));
      goto code_r0x02007170;
    }
    iVar2 = target_020076b4(arg0);
    if (iVar2 == 0) {
      target_02093c68(arg0 + 0x10d4);
      return 0;
    }
    target_02007780(arg0);
    target_0219f120.method_0200355c((s32)(arg1), (s32)(0x800), (s32)(-1));
    target_02092b9c((ushort)*(undefined4 *)(arg0 + 0x10cc));
    arg2 = arg2 - 0x800;
    arg1 = arg1 + 0x800;
  } while( true );
}

