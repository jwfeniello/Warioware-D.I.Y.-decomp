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
extern "C" u64 target_020b3f68(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a2bf4[];
extern "C" u8 target_021a2c1c[];
extern "C" u8 target_021fef88[];
extern "C" u8 target_021fef9c[];
extern "C" u8 target_021fefcc[];
extern "C" void target_0200906c(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ea20(...);
extern "C" void target_021f706c(...);

struct Object_021a0b5c {
    void method_0200906c(s32, s32, s32, s32, s32, s32, s32);
};
extern "C" Object_021a0b5c target_021a0b5c;
extern "C" void ov018_021f5298_usa_global_method_raw(void *arg0)

{
  uint uVar1;
  undefined2 uVar2;
  uint uVar3;
  void *arg0_00;
  int iVar4;
  uint uVar5;
  short *psVar6;
  uint uVar7;
  short *psVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  int iVar15;
  bool bVar16;
  ulonglong uVar17;
  int iStack_48;
  int iStack_38;
  short asStack_34 [8];
  
  iVar11 = (*(s32 *)target_021a2bf4);
  iVar10 = (*(s32 *)target_021a2bf4) + 1;
  uVar7 = (*(s32 *)target_021a2bf4) >> 0x1f;
  iVar12 = *(int *)((int)((u8 *)arg0) + 0x1c600);
  if ((int)(uint)*(byte *)((*(s32 *)target_021a2c1c) + 6) <= iVar10) {
    iVar10 = 0;
  }
  uVar5 = (*(s32 *)target_021a2bf4) * -0x80000000 + uVar7 >> 0x1f | uVar7 << 1;
  if (uVar5 == uVar7) {
    target_021a0b5c.method_0200906c((s32)(0), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
  }
  else {
    target_021a0b5c.method_0200906c((s32)(0), (s32)(6), (s32)(0x18), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
  }
  uVar3 = iVar10 >> 0x1f;
  uVar1 = iVar10 * -0x80000000 + uVar3 >> 0x1f | uVar3 << 1;
  if (uVar1 == uVar3) {
    target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0), (s32)(6));
  }
  else {
    target_021a0b5c.method_0200906c((s32)(0x18), (s32)(6), (s32)(0x10), (s32)(0xf), (s32)((void *)((int)((u8 *)arg0) + 0x2528)), (s32)(0x18), (s32)(6));
  }
  (*(s32 *)(target_020c94f4+0x1f4)) = -0x20;
  uVar17 = target_020b3f68((iVar12 + iVar11 * -0xf0000) * 0xc0,0xf0000);
  iVar12 = (int)uVar17 + 0x20;
  uVar2 = (undefined2)((uint)(iVar12 * 0x10000) >> 0x10);
  *(undefined2 *)((int)((u8 *)arg0) + 0xda28) = uVar2;
  *(undefined2 *)((int)((u8 *)arg0) + 0xdb98) = uVar2;
  *(short *)((int)((u8 *)arg0) + 0xdd08) = (short)iVar12 + -1;
  *(short *)((int)((u8 *)arg0) + 0x18128) = -(short)(*(s32 *)(target_020c94f4+0x1f4));
  *(short *)((int)((u8 *)arg0) + 0x18408) = 2 - (short)(*(s32 *)(target_020c94f4+0x1f4));
  if (uVar5 == uVar7) {
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x181dc),0xe1);
  }
  else {
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x181dc),0xe2);
  }
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x184bc),(short)((uint)((iVar11 * 2 + 0xb2) * 0x10000) >> 0x10)
               );
  *(short *)((int)((u8 *)arg0) + 0x18298) = 0xc0 - (short)(*(s32 *)(target_020c94f4+0x1f4));
  *(short *)((int)((u8 *)arg0) + 0x18578) = 0xc2 - (short)(*(s32 *)(target_020c94f4+0x1f4));
  if (uVar1 == uVar3) {
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x1834c),0xe1);
  }
  else {
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x1834c),0xe2);
  }
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x1862c),(short)((uint)((iVar10 * 2 + 0xb2) * 0x10000) >> 0x10)
               );
  iStack_48 = (*(s32 *)target_021a2bf4) << 3;
  iVar10 = 0xf - (*(s32 *)(target_020c94f4+0x1f4));
  iVar12 = 5;
  psVar6 = asStack_34;
  psVar8 = (short *)&(*(u8 *)target_021fef88);
  do {
    iVar12 = iVar12 + -1;
    *psVar6 = *psVar8;
    psVar6 = psVar6 + 1;
    psVar8 = psVar8 + 1;
  } while (iVar12 != 0);
  iVar12 = 0;
  do {
    iVar14 = iVar12 * 0x18 + iVar10;
    iVar15 = 0;
    iStack_38 = -1;
    do {
      iVar13 = iVar12 + iStack_48;
      uVar7 = (uint)*(byte *)((*(s32 *)target_021a2c1c) + 6);
      if (uVar7 == 0) {
        uVar7 = 1;
      }
      iVar4 = (iVar11 + 1U) * 8;
      uVar5 = iVar11 + 1U;
      if (iVar4 <= iVar13) {
        iVar4 = uVar7 * 8;
        uVar5 = uVar7;
      }
      if ((int)(iVar13 + uVar5 * -8) < 0 == SBORROW4(iVar13,iVar4)) {
        iVar13 = 0;
        iStack_48 = -iVar12;
      }
      uVar7 = (uint)*(byte *)((int)((u8 *)arg0) + iVar13 + iVar15 * 0xc0 + 0x1c620);
      iVar4 = (iVar15 * 0xb + iVar12) * 0x170;
      if (uVar7 == 0) {
        target_0200ea20((void *)((int)((u8 *)arg0) + iVar4 + 0x13204),0);
      }
      else {
        arg0_00 = (void *)((int)((u8 *)arg0) + iVar4 + 0x13204);
        target_0200aa2c((void *)((int)((u8 *)arg0_00) + 200),
                      (short)((uVar7 + (int)*(short *)(&(*(u8 *)target_021fef9c) + iVar15 * 2)) * 0x10000 >>
                             0x10));
        target_0200ea20(arg0_00,1);
      }
      *(short *)((int)((u8 *)arg0) + iVar4 + 0x13218) = (short)((uint)(iVar14 * 0x10000) >> 0x10);
      *(short *)((int)((u8 *)arg0) + iVar4 + 0x1321a) = (short)iVar15 * 0x14 + 0x46;
      *(undefined1 *)((int)((u8 *)arg0) + iVar4 + 0x132e2) = 1;
      uVar5 = 0;
      do {
        if ((uVar7 & 1 << (uVar5 & 0xff)) == 0) {
          if (*(char *)((int)((u8 *)arg0) + 0x1c5d0) != '\0') {
            iVar4 = *(int *)((int)((u8 *)arg0) + 0x1c5f0);
            bVar16 = uVar5 + iVar13 * 4 == iVar4;
            if (bVar16) {
              iVar4 = *(int *)((int)((u8 *)arg0) + 0x1c5cc);
            }
            if (bVar16 && iVar4 == 1) {
              *(undefined1 *)((int)((u8 *)arg0) + 0x1c5d3) = 1;
            }
          }
        }
        else {
          iVar4 = *(int *)((int)((u8 *)arg0) + 0x1c5f0);
          iVar9 = uVar5 + iVar13 * 4;
          bVar16 = iVar9 == iVar4;
          if (bVar16) {
            iVar9 = (int)asStack_34[iVar15];
            iVar4 = iStack_38;
          }
          if (bVar16 && iVar9 == iVar4) {
            asStack_34[iVar15] = (short)*(undefined4 *)(&(*(u8 *)target_021fefcc) + uVar5 * 4) + (short)iVar14;
          }
        }
        uVar5 = uVar5 + 1;
      } while ((int)uVar5 < 4);
      iVar15 = iVar15 + 1;
    } while (iVar15 < 5);
    iVar12 = iVar12 + 1;
  } while (iVar12 < 0xb);
  iVar11 = 0;
  iVar10 = 0;
  do {
    iVar12 = iVar10 + 0xb;
    iVar10 = iVar10 + 1;
    if ((*(byte *)((int)((u8 *)arg0) + iVar12 * 0x170 + 0xceb4) & 0xf) >> 3 != 0) {
      iVar11 = 1;
    }
  } while (iVar10 < 5);
  iVar10 = 0;
  do {
    target_021f706c(arg0,iVar10,asStack_34[iVar10],iVar11);
    iVar10 = iVar10 + 1;
  } while (iVar10 < 5);
  return;
}

