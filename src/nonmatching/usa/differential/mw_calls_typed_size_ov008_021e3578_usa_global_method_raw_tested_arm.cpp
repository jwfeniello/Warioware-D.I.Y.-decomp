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
extern "C" s32 target_0202878c(...);
extern "C" s32 target_0202da58(...);
extern "C" u8 target_021a2d24[];
extern "C" void target_020075e0(...);
extern "C" void target_020956d8(...);

struct Object_021a2d7a {
    void method_020956d8(s32, s32);
};
extern "C" Object_021a2d7a target_021a2d7a;
struct Object_0219f920 {
    void method_020075e0(s32);
};
extern "C" Object_0219f920 target_0219f920;
extern "C" void ov008_021e3578_usa_global_method_raw(undefined *arg0)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  undefined *arg0_00;
  bool bVar7;
  
  uVar5 = 0x9e340;
  iVar6 = 0;
  do {
    arg0_00 = arg0 + iVar6 * 0x10000 + 0x24c8;
    iVar1 = target_0202da58(arg0_00);
    if (iVar1 == 0) goto code_r0x021e371c;
    bVar7 = false;
    switch(arg0_00[0xa5]) {
    case 0:
      goto code_r0x021e35e0;
    case 1:
      break;
    case 2:
      break;
    case 3:
      break;
    case 4:
      break;
    case 5:
code_r0x021e35e0:
      bVar7 = arg0_00[0xa6] == '\b';
      if ((!bVar7) && (iVar1 = target_0202878c((undefined *)((u32)target_021a2d24),arg0_00,1), iVar1 == 0)) {
        uVar3 = (uint)*(ushort *)(arg0_00 + 0xea7a);
        if (799 < uVar3) {
          uVar3 = 800;
        }
        if (*(ushort *)(arg0_00 + 0xea78) + uVar3 < 0x321) {
          *(ushort *)(arg0_00 + 0xea78) = *(ushort *)(arg0_00 + 0xea78) >> 1;
          *(short *)(arg0_00 + 0xea7a) = (short)(uVar3 >> 1);
        }
        else {
          *(undefined2 *)(arg0_00 + 0xea78) = 200;
          *(undefined2 *)(arg0_00 + 0xea7a) = 200;
        }
        uVar3 = *(uint *)(arg0_00 + 0xea6c);
        if (0x9e33f < *(uint *)(arg0_00 + 0xea6c)) {
          uVar3 = uVar5;
        }
        uVar4 = *(uint *)(arg0_00 + 0xea70);
        if (0x34bbf < *(uint *)(arg0_00 + 0xea70)) {
          uVar4 = 0x34bc0;
        }
        uVar2 = *(uint *)(arg0_00 + 0xea74);
        if (0x9e33f < *(uint *)(arg0_00 + 0xea74)) {
          uVar2 = uVar5;
        }
        if (0x9e340 < uVar3) {
          uVar3 = uVar5;
        }
        if (0x34bc0 < uVar4) {
          uVar4 = 0x34bc0;
        }
        if (0x9e340 < uVar2) {
          uVar2 = uVar5;
        }
        *(uint *)(arg0_00 + 0xea6c) = uVar3 >> 1;
        *(uint *)(arg0_00 + 0xea70) = uVar4 >> 1;
        *(uint *)(arg0_00 + 0xea74) = uVar2 >> 1;
      }
    default:
      goto code_r0x021e36ac;
    }
    bVar7 = true;
code_r0x021e36ac:
    if (bVar7) {
      *(undefined2 *)(arg0_00 + 0xea7a) = 0x50;
      *(undefined2 *)(arg0_00 + 0xea78) = 0x50;
      *(undefined4 *)(arg0_00 + 0xea6c) = 0xfd20;
      *(undefined4 *)(arg0_00 + 0xea70) = 0x5460;
      *(undefined4 *)(arg0_00 + 0xea74) = 0xfd20;
      arg0_00[0xa5] = 0;
    }
    arg0_00[0xa5] = 0;
    target_021a2d7a.method_020956d8((s32)((uint)(arg0_00 + 0xda)), (s32)(6));
    *(undefined2 *)(arg0_00 + 0xe0) = (*(u32 *)(target_021a2d24+0x54));
    *(undefined4 *)(arg0_00 + 0xe4) = (*(u32 *)(target_021a2d24+0x50));
    target_0219f920.method_020075e0((s32)((int)(arg0_00 + 0xf0)));
code_r0x021e371c:
    iVar6 = iVar6 + 1;
    if (1 < iVar6) {
      return;
    }
  } while( true );
}

