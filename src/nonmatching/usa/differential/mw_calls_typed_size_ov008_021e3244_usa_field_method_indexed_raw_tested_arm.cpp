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
extern "C" s32 target_0200aa84(...);
extern "C" s32 target_0202da58(...);
extern "C" s32 target_02032090(...);
extern "C" s32 target_02032274(...);
extern "C" s32 target_02039a64(...);
extern "C" u8 target_021a2bec[];
extern "C" u8 target_021a2c34[];
extern "C" void target_01ff87cc(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02011960(...);

struct Object_02011960 {
    u8 storage[368];
    void method_02011960(s32, s32);
};
struct Object_01ff87cc {
    u8 storage[40];
    void method_01ff87cc(s32, s32);
};
struct GameArrays {
    u8 reserved_0[140624];
    Object_01ff87cc items_22550[4];
    u8 reserved_225f0[32916];
    Object_02011960 items_2a684[24];
};
extern "C" void ov008_021e3244_usa_field_method_indexed_raw(undefined *arg0)

{
    GameArrays *owner=(GameArrays *)arg0;
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  int iVar9;
  undefined *arg0_00;
  int iVar10;
  uint uVar11;
  
  if ((*(s32 *)target_021a2c34) == 1) {
    iVar5 = target_0202da58(arg0 + (*(s32 *)target_021a2bec) * 0x10000 + 0x24c8);
    target_0200ea20(arg0 + 0x2eb84,iVar5);
    iVar5 = target_0202da58(arg0 + (*(s32 *)target_021a2bec) * 0x10000 + 0x24c8);
    if (iVar5 == 0) {
      return;
    }
    iVar5 = 0;
    bVar1 = arg0[(*(s32 *)target_021a2bec) * 0x10000 + 0x25ca];
    do {
      owner->items_2a684[iVar5].method_02011960((s32)(0), (s32)(0));
      iVar6 = target_02032090((int)(arg0 + (*(s32 *)target_021a2bec) * 0x10000 + 0x24c8),iVar5);
      arg0_00 = arg0 + (iVar5 + 0x18) * 0x170 + 0x2a684;
      if (iVar6 == 0) {
        target_02011960(arg0_00,1,0);
      }
      else {
        target_02011960(arg0_00,0,0);
        target_02039a64(arg0,arg0 + iVar5 * 0x114 + (*(s32 *)target_021a2bec) * 0x10000 + 0x25cf,
                      (int)(arg0_00 + 200),0);
      }
      iVar5 = iVar5 + 1;
      *(ushort *)(arg0_00 + 0x164) = *(ushort *)(arg0_00 + 0x164) & 0xfff | 0x2000;
    } while (iVar5 < 0x18);
    for (iVar5 = 0; iVar5 < (int)(uint)bVar1; iVar5 = iVar5 + 1) {
      target_02011960(arg0 + iVar5 * 0x170 + 0x2a684,0,1);
      iVar6 = (iVar5 + 0x18) * 0x170;
      *(ushort *)(arg0 + iVar6 + 0x2a7e8) = *(ushort *)(arg0 + iVar6 + 0x2a7e8) & 0xfff;
    }
    return;
  }
  if ((*(s32 *)target_021a2c34) != 2) {
    return;
  }
  iVar5 = target_0202da58(arg0 + (*(s32 *)target_021a2bec) * 0x10000 + 0x24c8);
  target_0200ea20(arg0 + 0x2f7dc,iVar5);
  iVar5 = 0;
  do {
    iVar9 = *(int *)(arg0 + iVar5 * 0x28 + 0x22554);
    iVar6 = target_02032274((int)(arg0 + (*(s32 *)target_021a2bec) * 0x10000 + 0x24c8),iVar5);
    iVar10 = 0;
    do {
      iVar3 = iVar10 >> 0x1f;
      uVar11 = 0;
      do {
        iVar7 = (int)uVar11 >> 0x1f;
        if (((uint)*(byte *)(iVar6 + (iVar10 << 1 & 7U) +
                                     (uVar11 << 1 & 0xfffffff8) + (iVar10 << 1 & 0xfffffff8U) * 0x18
                            ) << (uVar11 << 1 & 7) & 0x80) == 0) {
          cVar8 = '\x0e';
        }
        else {
          cVar8 = '\x01';
        }
        iVar7 = (uVar11 * 0x8000000 + iVar7 >> 0x1b | iVar7 << 5) - iVar7;
        iVar4 = iVar7 >> 0x1f;
        iVar7 = ((int)(iVar7 + ((uint)(iVar7 >> 2) >> 0x1d)) >> 3) * 0x20 +
                (int)(((uint)(iVar7 * 0x20000000 + iVar4) >> 0x1d | iVar4 << 3) - iVar4) / 2 +
                (((int)(uVar11 + ((uint)((int)uVar11 >> 4) >> 0x1b)) >> 5) * 0x800) / 2 +
                (((int)(iVar10 + ((uint)(iVar10 >> 2) >> 0x1d)) >> 3) * 0x100) / 2 +
                (((uint)(iVar10 * 0x20000000 + iVar3) >> 0x1d | iVar3 << 3) - iVar3) * 4;
        uVar2 = uVar11 & 1;
        bVar1 = *(byte *)(iVar9 + iVar7);
        uVar11 = uVar11 + 1;
        if (uVar2 == 0) {
          cVar8 = (bVar1 & 0xf0) + cVar8;
        }
        else {
          cVar8 = (bVar1 & 0xf) + cVar8 * '\x10';
        }
        *(char *)(iVar9 + iVar7) = cVar8;
      } while ((int)uVar11 < 0x60);
      iVar10 = iVar10 + 1;
    } while (iVar10 < 0x40);
    iVar6 = target_0200aa84(arg0 + (iVar5 + 4) * 0x170 + 0x2ed24);
    owner->items_22550[iVar5].method_01ff87cc((s32)(0x28), (s32)(iVar6 << 7));
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  return;
}

