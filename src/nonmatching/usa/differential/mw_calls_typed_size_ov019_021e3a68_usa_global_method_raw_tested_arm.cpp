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
extern "C" s32 target_02030a34(...);
extern "C" s32 target_02030f94(...);
extern "C" s32 target_020313b4(...);
extern "C" s8 target_02031618(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021cb850[];
extern "C" u8 target_0220b5e0[];
extern "C" void target_01ff82f0(...);
extern "C" void target_01ff9d5c(...);
extern "C" void target_02008e20(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ea20(...);
extern "C" void target_0200ee2c(...);
extern "C" void target_0200ef44(...);
extern "C" void target_0200ef78(...);
extern "C" void target_0200f084(...);
extern "C" void target_02033068(...);
extern "C" void target_02037bd4(...);
extern "C" void target_02037d3c(...);
extern "C" void target_02039d3c(...);
extern "C" void target_021e9ab0(...);
extern "C" void target_021f17e0(...);
extern "C" void target_02203568(...);
extern "C" void target_02204278(...);

struct Object_021a0ad0 {
    void method_02008e20(s32);
};
extern "C" Object_021a0ad0 target_021a0ad0;
struct Object_021a0b0c {
    void method_02008e20(s32);
};
extern "C" Object_021a0b0c target_021a0b0c;
extern "C" void ov019_021e3a68_usa_global_method_raw(undefined *arg0,undefined *arg1)

{
  char arg1_00;
  char cVar1;
  schar sVar2;
  short arg1_01;
  int iVar3;
  ushort uVar4;
  short arg2;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  target_02037bd4(arg0,arg1,'\0',1,0);
  arg0[0x58] = arg0[0x58] | 0x80;
  target_0200ea20(arg0 + 0x21678,0);
  target_0200f084(arg0 + 0x21678,0,0,8,'\x04');
  iVar9 = (*(s32 *)(target_0220b5e0+0xdc));
  *(undefined4 *)(arg0 + 0x2172c) = (*(u32 *)(target_0220b5e0+0xd8));
  *(int *)(arg0 + 0x21730) = iVar9 + -0x70;
  target_0200ea20(arg0 + 0x22f28,0);
  target_02037d3c(arg0,arg1,0);
  target_0200ee2c(arg0 + 0x2ac8,0);
  target_0200ee2c(arg0 + 0x2c38,0);
  target_0200ee2c(arg0 + 0x3088,0);
  target_0200ee2c(arg0 + 0x5308,1);
  target_0200ee2c(arg0 + 0x5478,1);
  target_0200ee2c(arg0 + 0x4bd8,0);
  target_0200ee2c(arg0 + 0x4d48,0);
  target_0200ee2c(arg0 + 0x4eb8,0);
  target_0200ee2c(arg0 + 0x55e8,0);
  target_0200ee2c(arg0 + 0x63b0,0);
  target_0200ea20(arg0 + 0x5028,0);
  target_0200ea20(arg0 + 0x5198,0);
  target_0200ea20(arg0 + 0x7bc8,0);
  target_0200ea20(arg0 + 0xa9f8,0);
  (*(u32 *)(target_020c94f4+0x64)) = 2;
  (*(u32 *)(target_020c94f4+0x70)) = 3;
  target_021a0ad0.method_02008e20((s32)(0));
  target_021a0b0c.method_02008e20((s32)(0));
  target_01ff9d5c(arg0 + 0x2b99c);
  iVar9 = 0;
  do {
    target_02033068(arg0 + iVar9 * 0x118 + 0x5db98);
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0xf);
  target_0200ea20(arg0 + 0x6d28,0);
  iVar9 = 0;
  do {
    iVar10 = iVar9 * 0x170;
    target_0200ea20(arg0 + iVar10 + 0x21828,0);
    target_0200ea20(arg0 + iVar10 + 0x24870,0);
    target_0200ea20(arg0 + iVar10 + 0x232e0,0);
    target_0200ea20(arg0 + iVar10 + 0x25e00,0);
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0xf);
  iVar10 = 0;
  iVar9 = 0;
  do {
    iVar3 = iVar9 + 1;
    arg0[iVar9 + 0x2b74d] = 0;
    iVar9 = iVar3;
  } while (iVar3 < 0xf);
  for (; iVar9 = target_020313b4((int)(*(u32 * *)target_021cb850)), iVar10 < iVar9; iVar10 = iVar10 + 1) {
    sVar2 = target_02031618((int)(*(u32 * *)target_021cb850),iVar10);
    arg0[iVar10 + 0x2b74d] = sVar2;
  }
  *(undefined4 *)(arg0 + 0x2b768) = 0xffffffff;
  iVar9 = target_020313b4((int)(*(u32 * *)target_021cb850));
  if ((*(int *)(arg0 + 0x2b768) == -1) ||
     (iVar10 = target_02030a34((*(u32 * *)target_021cb850),*(int *)(arg0 + 0x2b768),0), iVar10 == 0)) {
    *(int *)(arg0 + 0x2b768) = (int)(char)arg0[0x2b74d];
    *(int *)(arg0 + 0x2b814) = (int)(char)arg0[0x2b74d];
    target_02203568(arg0);
    target_02204278(arg0,(*(s32 *)(target_0220b5e0+0x420)),(*(s32 *)(target_0220b5e0+0x424)) + -0x70);
  }
  iVar10 = 0;
  puVar5 = (undefined *)0xf;
  do {
    iVar3 = iVar10 * 0x170;
    iVar10 = iVar10 + 1;
    arg0[iVar3 + 0x21840] = 0xf;
  } while (iVar10 < 0xf);
  for (iVar10 = 0; iVar10 < iVar9; iVar10 = iVar10 + 1) {
    puVar5 = arg0 + (char)arg0[iVar10 + 0x2b74d] * 0x170 + 0x21000;
    arg0[(char)arg0[iVar10 + 0x2b74d] * 0x170 + 0x21840] = (char)iVar10;
  }
  iVar10 = 0;
  while ((iVar10 < iVar9 &&
         (puVar5 = (undefined *)(int)(char)arg0[iVar10 + 0x2b74d],
         *(undefined **)(arg0 + 0x2b768) != puVar5))) {
    iVar10 = iVar10 + 1;
  }
  for (iVar3 = 0; uVar4 = (ushort)puVar5, iVar3 < iVar9; iVar3 = iVar3 + 1) {
    puVar6 = arg0 + (char)arg0[iVar3 + 0x2b74d] * 0x170 + 0x21828;
    target_0200ea20(puVar6,1);
    puVar6[0xde] = (char)iVar3 + '\x01';
    if (iVar3 == iVar10) {
      uVar4 = *(ushort *)(puVar6 + 0x164);
    }
    iVar8 = iVar3 + (0xf - iVar9) / 2;
    if (iVar3 == iVar10) {
      uVar4 = uVar4 & 0xfff;
    }
    else {
      uVar4 = *(ushort *)(puVar6 + 0x164) & 0xfff | 0x2000;
    }
    *(ushort *)(puVar6 + 0x164) = uVar4;
    iVar11 = (iVar8 * -5 + 0x87) * 0x10000;
    puVar5 = (undefined *)(iVar11 >> 0x10);
    target_0200ef44(puVar6,(short)((uint)((iVar8 * 0xb + 0x36) * 0x10000) >> 0x10),
                  (short)((uint)iVar11 >> 0x10));
  }
  for (iVar3 = 0; iVar3 < iVar9; iVar3 = iVar3 + 1) {
    arg1_00 = arg0[iVar3 + 0x2b74d];
    iVar8 = (int)arg1_00;
    iVar11 = iVar8 * 0x170;
    puVar5 = arg0 + iVar11 + 0x24870;
    target_0200ea20(puVar5,1);
    target_0200ea20(arg0 + iVar11 + 0x232e0,1);
    target_0200ea20(arg0 + iVar11 + 0x25e00,1);
    if (iVar3 == iVar10) {
      target_0200aa2c(puVar5 + 200,0xdb);
    }
    else {
      target_0200aa2c(puVar5 + 200,0xda);
    }
    iVar7 = iVar8 * 0x170;
    cVar1 = (char)iVar3 + '\x01';
    puVar6 = arg0 + iVar7 + 0x25e00;
    (arg0 + iVar7 + 0x24870)[0xde] = cVar1;
    (arg0 + iVar7 + 0x232e0)[0xde] = cVar1;
    puVar6[0xde] = cVar1;
    iVar11 = ((iVar3 - iVar10) + 0x5d) * 0x10000;
    arg1_01 = (short)((uint)iVar11 >> 0x10);
    arg2 = (short)((uint)((((iVar3 - iVar10) + 1) * -0xe + 0x4a) * 0x10000) >> 0x10);
    target_0200ef44(arg0 + iVar7 + 0x24870,arg1_01,arg2);
    target_0200ef44(arg0 + iVar7 + 0x232e0,arg1_01,arg2);
    target_0200ef44(puVar6,(short)((uint)(((iVar11 >> 0x10) + -0x2e) * 0x10000) >> 0x10),arg2);
    target_01ff82f0(arg0 + iVar8 * 0x28 + 0x25f0,8,2);
    puVar5 = (undefined *)target_02030f94((int)(*(u32 * *)target_021cb850),iVar8);
    target_021f17e0(arg0,arg1_00,puVar6,puVar5,0xe);
  }
  arg0[0x22e96] = (char)iVar10 + '\x01';
  target_021e9ab0(arg0);
  target_0200ef78(arg0 + 0x22db8,arg0 + *(int *)(arg0 + 0x2b768) * 0x170 + 0x21828);
  target_02039d3c(arg0);
  return;
}

