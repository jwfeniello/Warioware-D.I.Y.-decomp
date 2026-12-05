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
extern "C" s16 target_0200eed4(...);
extern "C" s16 target_0200eeec(...);
extern "C" u16 * target_020059b4(...);
extern "C" u8 target_020c97d8[];
extern "C" void target_02005ba4(...);
extern "C" void target_0200f084(...);

struct Object_0200f084 {
    u8 storage[368];
    void method_0200f084(s32, s32, s32, s32);
};
struct GameArrays {
    u8 reserved_0[16356];
    Object_0200f084 items_3fe4[12];
};
extern "C" void ov007_021e08f4_usa_field_method_indexed_raw(undefined *arg0,undefined *arg1)

{
    GameArrays *owner=(GameArrays *)arg0;
  byte bVar1;
  short sVar2;
  short sVar3;
  short *psVar4;
  undefined *puVar5;
  undefined4 uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  
  bVar1 = arg1[0xbc];
  psVar4 = (short *)target_020059b4((undefined *)((u32)target_020c97d8));
  sVar2 = *psVar4;
  puVar5 = (unsigned char *)(target_020059b4((undefined *)((u32)target_020c97d8)));
  iVar8 = (uint)*(ushort *)(puVar5 + 2) - *(int *)(arg0 + 0x11f58);
  if (iVar8 < -4) {
    iVar8 = -4;
  }
  uVar6 = *(undefined4 *)(arg0 + 0x11f78);
  if (4 < iVar8) {
    iVar8 = 4;
  }
  *(short *)(arg1 + 0x14) =
       (short)*(undefined4 *)(arg0 + 0x11f74) + (sVar2 - (short)*(undefined4 *)(arg0 + 0x11f54));
  *(short *)(arg1 + 0x16) = (short)uVar6 + (short)iVar8;
  sVar2 = target_0200eed4(arg1);
  sVar3 = target_0200eeec(arg1);
  target_0200f084(arg0 + 0x4fb4,sVar2,(int)sVar3,0,'\x04');
  iVar8 = (bVar1 - 1) * 0xc;
  iVar9 = *(int *)(arg0 + iVar8 + 0xf368);
  iVar10 = 0;
  while( true ) {
    if (iVar9 <= iVar10) goto code_r0x021e0ab4;
    sVar2 = target_0200eed4(arg1);
    if (sVar2 < *(short *)(*(int *)(*(int *)(arg0 + 0xf3d8) * 4 + 0x21e5474) + iVar10 * 2)) break;
    iVar10 = iVar10 + 1;
  }
  iVar11 = 0;
  do {
    iVar7 = *(int *)(arg0 + iVar11 * 0xc + 0xf368);
    if (((iVar7 != -1) && (iVar7 < iVar9)) && (iVar10 <= iVar7)) {
      *(int *)(arg0 + iVar11 * 0xc + 0xf368) = iVar7 + 1;
      owner->items_3fe4[(iVar11 + 1)].method_0200f084((s32)(*(short *)(*(int *)(*(int *)(arg0 + 0xf3d8) * 4 + 0x21e5474) +
                              *(int *)(arg0 + iVar11 * 0xc + 0xf368) * 2)), (s32)(0x2c), (s32)(8), (s32)('\x04'));
    }
    iVar11 = iVar11 + 1;
  } while (iVar11 < 10);
  *(int *)(arg0 + iVar8 + 0xf368) = iVar10;
  target_02005ba4(arg0 + 0xf350,0xef);
code_r0x021e0ab4:
  iVar10 = *(int *)(arg0 + 0xf3d8);
  do {
    iVar10 = iVar10 + -1;
    if (iVar10 <= iVar9) goto code_r0x021e0bb4;
    sVar2 = target_0200eed4(arg1);
  } while (sVar2 <= *(short *)(*(int *)(*(int *)(arg0 + 0xf3d8) * 4 + 0x21e5474) + iVar10 * 2));
  iVar11 = 0;
  do {
    iVar7 = *(int *)(arg0 + iVar11 * 0xc + 0xf368);
    if (((iVar7 != -1) && (iVar9 < iVar7)) && (iVar7 <= iVar10)) {
      *(int *)(arg0 + iVar11 * 0xc + 0xf368) = iVar7 + -1;
      owner->items_3fe4[(iVar11 + 1)].method_0200f084((s32)(*(short *)(*(int *)(*(int *)(arg0 + 0xf3d8) * 4 + 0x21e5474) +
                              *(int *)(arg0 + iVar11 * 0xc + 0xf368) * 2)), (s32)(0x2c), (s32)(8), (s32)('\x04'));
    }
    iVar11 = iVar11 + 1;
  } while (iVar11 < 10);
  *(int *)(arg0 + iVar8 + 0xf368) = iVar10;
  target_02005ba4(arg0 + 0xf350,0xef);
code_r0x021e0bb4:
  iVar8 = 0;
  do {
    if (-1 < *(int *)(arg0 + iVar8 * 0xc + 0xf368)) {
      arg0[(iVar8 + 1) * 0x170 + 0x40c2] = (char)*(int *)(arg0 + iVar8 * 0xc + 0xf368) + '\x01';
    }
    iVar8 = iVar8 + 1;
  } while (iVar8 < 10);
  arg0[(uint)bVar1 * 0x170 + 0x40c2] = 0;
  return;
}

