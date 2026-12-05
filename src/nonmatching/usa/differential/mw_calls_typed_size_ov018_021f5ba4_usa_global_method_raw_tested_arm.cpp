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
extern "C" u8 target_020c94f4[];
extern "C" void target_0200906c(...);
extern "C" void target_0200aa2c(...);

struct Object_021a0b5c {
    void method_0200906c(s32, s32, s32, s32, s32, s32, s32);
};
extern "C" Object_021a0b5c target_021a0b5c;
extern "C" void ov018_021f5ba4_usa_global_method_raw(void *arg0,uint arg1,uint arg2,uint arg3,uint arg4,uint arg5,int arg6)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint auStack_38 [4];
  uint uStack_28;
  
  uStack_28 = arg3;
  if ((*(s8 *)(target_020c94f4+0x258)) == '\0') {
    uVar1 = (int)arg1 >> 0x1f;
    if ((arg1 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
      target_021a0b5c.method_0200906c((s32)(0), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
    }
    else {
      target_021a0b5c.method_0200906c((s32)(0), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
    }
    uVar1 = (int)arg4 >> 0x1f;
    if (arg6 < 0x20) {
      if ((arg4 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
        target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
      }
      else {
        target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
      }
      uVar1 = (int)arg5 >> 0x1f;
      if ((arg5 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
        target_021a0b5c.method_0200906c((s32)(0x30), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
      }
      else {
        target_021a0b5c.method_0200906c((s32)(0x30), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
      }
    }
    else {
      uVar3 = (int)arg2 >> 0x1f;
      if (arg6 < 0x41) {
        if ((arg4 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
          target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
        }
        else {
          target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
        }
        if ((arg2 * -0x80000000 + uVar3 >> 0x1f | uVar3 << 1) == uVar3) {
          target_021a0b5c.method_0200906c((s32)(0x28), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
        }
        else {
          target_021a0b5c.method_0200906c((s32)(0x28), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
        }
      }
      else {
        uVar1 = (int)arg3 >> 0x1f;
        if ((arg3 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
          target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(8), (s32)(6));
        }
        else {
          target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x20), (s32)(6));
        }
        if ((arg2 * -0x80000000 + uVar3 >> 0x1f | uVar3 << 1) == uVar3) {
          target_021a0b5c.method_0200906c((s32)(0x28), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
        }
        else {
          target_021a0b5c.method_0200906c((s32)(0x28), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
        }
      }
    }
  }
  if (arg6 < -0xc) {
    auStack_38[0] = arg4;
    auStack_38[1] = arg6 + 0xc0;
    auStack_38[2] = arg5;
    auStack_38[3] = arg6 + 0x180;
  }
  else if (arg6 < 0xb5) {
    auStack_38[0] = arg1;
    auStack_38[1] = arg6;
    auStack_38[2] = arg4;
    auStack_38[3] = arg6 + 0xc0;
  }
  else {
    auStack_38[0] = arg1;
    auStack_38[1] = arg6;
    auStack_38[2] = arg2;
    auStack_38[3] = arg6 + -0xc0;
  }
  iVar2 = 0;
  do {
    uVar1 = auStack_38[iVar2 * 2 + 1];
    *(short *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x18128) = (short)uVar1;
    *(short *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x18408) = (short)uVar1 + 2;
    uVar3 = auStack_38[iVar2 * 2];
    uVar1 = (int)uVar3 >> 0x1f;
    if ((uVar3 * -0x80000000 + uVar1 >> 0x1f | uVar1 << 1) == uVar1) {
      target_0200aa2c((void *)((int)((u8 *)arg0) + (iVar2 + 0x37) * 0x170 + 0x132cc),0xe1);
    }
    else {
      target_0200aa2c((void *)((int)((u8 *)arg0) + (iVar2 + 0x37) * 0x170 + 0x132cc),0xe2);
    }
    target_0200aa2c((void *)((int)((u8 *)arg0) + (iVar2 + 0x39) * 0x170 + 0x132cc),
                  (short)((uVar3 * 2 + 0xb2) * 0x10000 >> 0x10));
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  return;
}

