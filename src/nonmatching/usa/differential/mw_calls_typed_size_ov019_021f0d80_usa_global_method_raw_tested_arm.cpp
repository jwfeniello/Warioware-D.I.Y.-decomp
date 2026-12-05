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
extern "C" s32 target_02030f94(...);
extern "C" s32 target_020313b4(...);
extern "C" u8 target_021cb850[];
extern "C" u8 target_0220b5e0[];
extern "C" u8 target_0220f344[];
extern "C" void target_0200136c(...);
extern "C" void target_02005ba4(...);
extern "C" void target_02009380(...);
extern "C" void target_02009770(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ea20(...);
extern "C" void target_0200ee98(...);
extern "C" void target_0200ef44(...);
extern "C" void target_0200ef78(...);
extern "C" void target_021e9ab0(...);
extern "C" void target_021f168c(...);
extern "C" void target_021f17e0(...);
extern "C" void target_02203568(...);
extern "C" void target_02204278(...);

struct Object_0220f170 {
    void method_0200136c();
};
extern "C" Object_0220f170 target_0220f170;
struct Object_021a0ad0 {
    void method_02009380(s32, s32, s32);
};
extern "C" Object_021a0ad0 target_021a0ad0;
struct Object_021a0b0c {
    void method_02009770(s32, s32, s32, s32, s32);
};
extern "C" Object_021a0b0c target_021a0b0c;
extern "C" void ov019_021f0d80_usa_global_method_raw(undefined *arg0,undefined *arg1)

{
  char arg1_00;
  char cVar1;
  int iVar2;
  short arg1_01;
  short arg2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  undefined *arg0_00;
  undefined *arg1_02;
  undefined *arg0_01;
  int iVar6;
  int iVar7;
  int arg1_03;
  
  arg0[0x22f68] = arg0[0x22f68] & 0xfe | 1;
  target_0200ea20(arg0 + 0x22f28,1);
  target_0220f170.method_0200136c();
  target_021a0ad0.method_02009380((s32)((undefined *)((u32)target_0220f344)), (s32)(0), (s32)(0));
  target_021a0b0c.method_02009770((s32)(3), (s32)(4), (s32)(0x1e1), (s32)(0x20), (s32)(5));
  target_0200ef78(arg0 + 0x22db8,arg0 + *(int *)(arg0 + 0x2b768) * 0x170 + 0x21828);
  uVar3 = (uint)(byte)arg1[0xbc];
  if (*(uint *)(arg0 + 0x2b768) != uVar3) {
    *(uint *)(arg0 + 0x2b768) = uVar3;
    *(uint *)(arg0 + 0x2b814) = uVar3;
    target_02203568(arg0);
    target_02204278(arg0,(*(s32 *)(target_0220b5e0+0x568)),(*(s32 *)(target_0220b5e0+0x56c)) + -0x70);
  }
  target_0200ee98(arg0 + *(int *)(arg0 + 0x2b768) * 0x170 + 0x21828);
  iVar2 = target_020313b4((*(s32 *)target_021cb850));
  iVar6 = 0;
  while ((iVar6 < iVar2 && (*(int *)(arg0 + 0x2b768) != (int)(char)arg0[iVar6 + 0x2b74d]))) {
    iVar6 = iVar6 + 1;
  }
  for (iVar7 = 0; iVar7 < iVar2; iVar7 = iVar7 + 1) {
    arg1_00 = arg0[iVar7 + 0x2b74d];
    arg1_03 = (int)arg1_00;
    if (iVar7 == iVar6) {
      iVar5 = arg1_03 * 0x170;
      arg1_02 = arg0 + iVar5 + 0x21828;
      arg1_02[0xde] = 0;
      puVar4 = arg0 + iVar5 + 0x24870;
      *(ushort *)(arg1_02 + 0x164) = *(ushort *)(arg1_02 + 0x164) & 0xfff;
      target_0200aa2c(puVar4 + 200,0xdb);
      puVar4[0xde] = 0;
      arg0_01 = arg0 + iVar5 + 0x232e0;
      arg0_00 = arg0 + iVar5 + 0x25e00;
      arg0_01[0xde] = 0;
      *(ushort *)(arg0_00 + 0x164) = *(ushort *)(arg0_00 + 0x164) & 0xfff;
      arg0_00[0xde] = 0;
      target_0200ef78(arg0 + 0x22db8,arg1_02);
      arg0[0x22e96] = 0;
    }
    else {
      iVar5 = arg1_03 * 0x170;
      cVar1 = (char)iVar7 + '\x01';
      *(ushort *)(arg0 + iVar5 + 0x2198c) = *(ushort *)(arg0 + iVar5 + 0x2198c) & 0xfff | 0x2000;
      arg0[iVar5 + 0x21906] = cVar1;
      puVar4 = arg0 + iVar5 + 0x24870;
      puVar4[0xde] = cVar1;
      arg0_01 = arg0 + iVar5 + 0x232e0;
      arg0_01[0xde] = cVar1;
      arg0_00 = arg0 + iVar5 + 0x25e00;
      *(ushort *)(arg0_00 + 0x164) = *(ushort *)(arg0_00 + 0x164) & 0xfff | 0x2000;
      arg0_00[0xde] = cVar1;
      target_0200aa2c(puVar4 + 200,0xda);
    }
    iVar5 = ((iVar7 - iVar6) + 0x5d) * 0x10000;
    arg1_01 = (short)((uint)iVar5 >> 0x10);
    arg2 = (short)((uint)((((iVar7 - iVar6) + 1) * -0xe + 0x4a) * 0x10000) >> 0x10);
    target_0200ef44(puVar4,arg1_01,arg2);
    target_0200ef44(arg0_01,arg1_01,arg2);
    target_0200ef44(arg0_00,(short)((uint)(((iVar5 >> 0x10) + -0x2e) * 0x10000) >> 0x10),arg2);
    if (iVar6 < iVar7) {
      iVar5 = 0xc;
    }
    else {
      iVar5 = 0xe;
    }
    puVar4 = (undefined *)target_02030f94((*(s32 *)target_021cb850),arg1_03);
    target_021f17e0(arg0,arg1_00,arg0_00,puVar4,iVar5);
  }
  target_021e9ab0(arg0);
  target_021f168c(arg0,0);
  target_02005ba4(arg0 + 0x29d8,0xd4);
  return;
}

