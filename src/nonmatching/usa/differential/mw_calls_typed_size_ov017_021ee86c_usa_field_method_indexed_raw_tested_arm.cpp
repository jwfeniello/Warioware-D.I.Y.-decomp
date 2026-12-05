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
extern "C" s32 target_020310a4(...);
extern "C" s32 target_02031458(...);
extern "C" u64 target_020b4174(...);
extern "C" u8 target_021a2bcc[];
extern "C" u8 target_021a2c88[];
extern "C" u8 target_021a2c8c[];
extern "C" u8 target_021cb850[];
extern "C" u8 target_021ff900[];
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ea20(...);

struct Object_0200ea20 {
    u8 storage[216];
    void method_0200ea20(s32);
};
struct Object_0200aa2c {
    u8 storage[368];
    void method_0200aa2c(s32);
};
struct GameArrays {
    u8 reserved_0[61432];
    Object_0200ea20 items_eff8[4];
    u8 reserved_f358[6088];
    Object_0200aa2c items_10b20[4];
};
extern "C" void ov017_021ee86c_usa_field_method_indexed_raw(void *arg0)

{
    GameArrays *owner=(GameArrays *)arg0;
  short sVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  short sVar5;
  uint arg1;
  int iVar6;
  uint uVar7;
  uint arg1_00;
  void *arg0_00;
  bool bVar8;
  ulonglong uVar9;
  
  uVar7 = *(uint *)((int)((u8 *)arg0) + 0xef2c);
  if (((int)uVar7 < 0) && (-0x8001 < (int)uVar7)) {
    return;
  }
  arg1 = target_02031458((*(s32 *)target_021cb850),(*(s32 *)target_021a2bcc),(*(s32 *)target_021a2c8c));
  iVar6 = target_020310a4((*(s32 *)target_021cb850),(*(s32 *)target_021a2bcc),(*(s32 *)target_021a2c8c));
  arg1_00 = *(uint *)(&(*(u8 *)target_021ff900) + iVar6 * 4);
  uVar9 = target_020b4174(uVar7,arg1_00 * arg1);
  uVar7 = (uint)(uVar9 >> 0x20);
  *(uint *)((int)((u8 *)arg0) + 0xef2c) = uVar7;
  iVar6 = target_020310a4((*(s32 *)target_021cb850),(*(s32 *)target_021a2bcc),(*(s32 *)target_021a2c8c));
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x110e0),(short)((uint)((iVar6 + 0xc5) * 0x10000) >> 0x10));
  *(undefined4 *)((int)((u8 *)arg0) + 0x1110c) = 0;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x11018),(uint)(*(char *)((int)((u8 *)arg0) + 0x1cda9) == '\0'));
  if ((*(char *)((int)((u8 *)arg0) + 0x1cda8) == '\0') || (*(char *)((int)((u8 *)arg0) + 0x1cda9) != '\0')) {
    iVar6 = 0;
  }
  else {
    iVar6 = 1;
  }
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x11188),iVar6);
  iVar6 = 0;
  do {
    arg0_00 = (void *)((int)((u8 *)arg0) + iVar6 * 0x170 + 0x10a58);
    target_0200ea20(arg0_00,(uint)(*(char *)((int)((u8 *)arg0) + 0x1cda9) == '\0'));
    if (iVar6 < (int)arg1) {
      sVar5 = (short)iVar6 + 0x3b;
    }
    else {
      sVar5 = (short)iVar6 + 0x43;
    }
    target_0200aa2c((void *)((int)((u8 *)arg0_00) + 200),sVar5);
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  iVar6 = 0;
  bVar4 = true;
  do {
    iVar2 = iVar6 * 0xd8;
    iVar3 = (iVar6 + 1) * 0xd8;
    sVar5 = *(short *)((int)((u8 *)arg0) + iVar2 + 0xf030);
    sVar1 = *(short *)((int)((u8 *)arg0) + iVar3 + 0xf030);
    iVar6 = iVar6 + 1;
    bVar8 = sVar5 != sVar1;
    if (bVar8) {
      sVar5 = *(short *)((int)((u8 *)arg0) + iVar2 + 0xf032);
      sVar1 = *(short *)((int)((u8 *)arg0) + iVar3 + 0xf032);
    }
    if (bVar8 && sVar5 != sVar1) {
      bVar4 = false;
    }
  } while (iVar6 < 3);
  iVar6 = 0;
  do {
    owner->items_eff8[iVar6].method_0200ea20((s32)((uint)!bVar4));
    iVar6 = iVar6 + 1;
  } while (iVar6 < 4);
  if ((*(char *)((int)((u8 *)arg0) + 0x1cda8) == '\0') && (*(char *)((int)((u8 *)arg0) + 0x1cda9) != '\0')) {
    target_0200ea20((void *)((int)((u8 *)arg0) + (*(s32 *)target_021a2c88) * 0xd8 + 0xeff8),1);
    return;
  }
  uVar9 = target_020b4174(uVar7,arg1_00);
  uVar9 = target_020b4174((uint)uVar9,arg1);
  iVar6 = (int)(uVar9 >> 0x20);
  owner->items_eff8[iVar6].method_0200ea20((s32)(1));
  owner->items_10b20[iVar6].method_0200aa2c((s32)((short)((uint)((iVar6 + 0x3f) * 0x10000) >> 0x10)));
  return;
}

