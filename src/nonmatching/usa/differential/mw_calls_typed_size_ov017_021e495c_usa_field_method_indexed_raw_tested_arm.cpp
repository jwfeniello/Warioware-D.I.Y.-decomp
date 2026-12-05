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
extern "C" M2C_UNK * target_02012c1c(...);
extern "C" s32 target_021f5de8(...);
extern "C" u32 target_021f2d0c(...);
extern "C" u8 target_021a2b63[];
extern "C" u8 target_021a2b8c[];
extern "C" u8 target_021a2bc0[];
extern "C" u8 target_021a2bc4[];
extern "C" u8 target_021a2c84[];
extern "C" u8 target_021a2c94[];
extern "C" u8 target_02202600[];
extern "C" void * target_01ff81fc(...);
extern "C" void target_01ff81c4(...);
extern "C" void target_01ff82f0(...);
extern "C" void target_01ff8398(...);
extern "C" void target_01ff84c8(...);
extern "C" void target_01ff8bc4(...);
extern "C" void target_01ff8f88(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_020169b0(...);
extern "C" void target_021f180c(...);
extern "C" void target_021f311c(...);
extern "C" void target_021f3518(...);

struct Object_02012c1c {
    u8 storage[128];
    void method_02012c1c(s32);
};
struct GameArrays {
    u8 reserved_0[119360];
    Object_02012c1c items_1d240[4];
    Object_02012c1c items_1d440[4];
};
extern "C" void ov017_021e495c_usa_field_method_indexed_raw(void *arg0,int arg1,uint arg2,uint arg3,int arg4,int arg5,int arg6,int arg7
                        )

{
    GameArrays *owner=(GameArrays *)arg0;
  int iVar1;
  int iVar2;
  void *pvVar3;
  short arg1_00;
  short arg1_01;
  int iVar4;
  undefined1 auStack_74 [40];
  undefined1 auStack_4c [40];
  
  *(uint *)((int)((u8 *)arg0) + 0x1dd54) = arg2;
  *(uint *)((int)((u8 *)arg0) + 0x1dd58) = arg3;
  *(int *)((int)((u8 *)arg0) + 0x1dd5c) = arg4;
  *(int *)((int)((u8 *)arg0) + 0x1dd60) = arg5;
  *(int *)((int)((u8 *)arg0) + 0x1dd64) = *(int *)((int)((u8 *)arg0) + 0x1dd54) / 2;
  *(int *)((int)((u8 *)arg0) + 0x1dd68) = *(int *)((int)((u8 *)arg0) + 0x1dd58) / 2;
  *(int *)((int)((u8 *)arg0) + 0x1dd8c) = arg6;
  *(int *)((int)((u8 *)arg0) + 0x1dd98) = *(int *)((int)((u8 *)arg0) + 0x1dd84) << 0xc;
  iVar2 = arg1 * 0x100 + 0x1ce40;
  iVar4 = 0;
  do {
    *(undefined2 *)((int)((u8 *)arg0) + iVar4 * 0x80 + arg1 * 0x100 + 0x1ce54) = 1;
    target_01ff82f0((void *)((int)((u8 *)arg0) + iVar4 * 0x80 + iVar2),
                  (int)(*(int *)((int)((u8 *)arg0) + 0x1dd54) +
                       ((uint)(*(int *)((int)((u8 *)arg0) + 0x1dd54) >> 2) >> 0x1d)) >> 3,
                  (int)(*(int *)((int)((u8 *)arg0) + 0x1dd58) +
                       ((uint)(*(int *)((int)((u8 *)arg0) + 0x1dd58) >> 2) >> 0x1d)) >> 3);
    iVar1 = iVar4 * 0x80 + arg1 * 0x100;
    iVar4 = iVar4 + 1;
    *(int *)((int)((u8 *)arg0) + iVar1 + 0x1ce58) = (int)(arg2 - arg4) / 2;
    *(int *)((int)((u8 *)arg0) + iVar1 + 0x1ce60) = (int)(arg3 - arg5) / 2;
    *(int *)((int)((u8 *)arg0) + iVar1 + 0x1ce5c) = (int)(arg2 + arg4) / 2;
    *(int *)((int)((u8 *)arg0) + iVar1 + 0x1ce64) = (int)(arg3 + arg5) / 2;
  } while (iVar4 < 2);
  if (arg7 == 0) {
    iVar4 = target_021f5de8(arg0);
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),iVar4);
    goto code_r0x021e4d08;
  }
  if (*(char *)((int)((u8 *)arg0) + 0x1cd9c) != '\0') {
    iVar2 = arg1 * 0x100 + 0x1ce40;
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),0);
    target_01ff8bc4((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),(uchar *)arg7);
    goto code_r0x021e4d08;
  }
  switch((*(u32 *)target_021a2c94)) {
  case 0:
  default:
code_r0x021e4cb4:
    iVar2 = arg1 * 0x100 + 0x1ce40;
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),0);
    target_01ff8bc4((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),(uchar *)arg7);
    break;
  case 1:
    goto code_r0x021e4cb4;
  case 2:
    iVar2 = arg1 * 0x100 + 0x1ce40;
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),0);
    target_01ff8f88((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),arg7,0xe,1,1);
    break;
  case 3:
    iVar4 = target_021f5de8(arg0);
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),iVar4);
    if ((*(s8 *)target_021a2b63) == '\0') {
      target_01ff81c4(auStack_4c);
      target_01ff82f0(auStack_4c,0x18,0x10);
      target_01ff8bc4(auStack_4c,(uchar *)arg7);
      target_01ff84c8((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),0,0,
                    (*(s32 *)target_021a2c84) << 3,(*(s32 *)target_021a2bc0) << 3,auStack_4c,(*(s32 *)target_021a2bc4) << 3,
                    (*(s32 *)target_021a2b8c) << 3);
      target_01ff81fc(auStack_4c);
    }
    break;
  case 4:
    iVar4 = target_021f5de8(arg0);
    target_01ff8398((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),iVar4);
    if ((*(s8 *)target_021a2b63) == '\0') {
      target_01ff81c4(auStack_74);
      iVar4 = (*(int *)((int)((u8 *)arg0) + 0x1cd90) + 1) * 2;
      target_01ff82f0(auStack_74,iVar4,iVar4);
      target_01ff8bc4(auStack_74,(uchar *)arg7);
      target_01ff84c8((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2),0,0,
                    (*(s32 *)target_021a2c84) << 3,(*(s32 *)target_021a2bc0) << 3,auStack_74,(*(s32 *)target_021a2bc4) << 3,
                    (*(s32 *)target_021a2b8c) << 3);
      target_01ff81fc(auStack_74);
    }
    break;
  case 5:
  }
code_r0x021e4d08:
  iVar2 = arg1 * 0x100 + 0x1ce40;
  owner->items_1d240[arg1].method_02012c1c((s32)((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2)));
  owner->items_1d440[arg1].method_02012c1c((s32)((void *)((int)((u8 *)arg0) + *(int *)((int)((u8 *)arg0) + 0x1dd40) * 0x80 + iVar2)));
  iVar2 = *(int *)((int)((u8 *)arg0) + 0x1dd84) * *(int *)((int)((u8 *)arg0) + 0x1dd5c);
  iVar4 = *(int *)((int)((u8 *)arg0) + 0x1dd84) * *(int *)((int)((u8 *)arg0) + 0x1dd60);
  if (*(int *)((int)((u8 *)arg0) + 0x1dddc) < iVar2) {
    iVar2 = *(int *)((int)((u8 *)arg0) + 0x1dddc);
  }
  if (*(int *)((int)((u8 *)arg0) + 0x1dde0) < iVar4) {
    iVar4 = *(int *)((int)((u8 *)arg0) + 0x1dde0);
  }
  *(short *)((int)((u8 *)arg0) + 0x1b984) = (short)*(undefined4 *)((int)((u8 *)arg0) + 0x1dd44) + 0x80;
  *(short *)((int)((u8 *)arg0) + 0x1b986) = (short)*(undefined4 *)((int)((u8 *)arg0) + 0x1dd48) + 0x60;
  *(short *)((int)((u8 *)arg0) + 0x1b98a) = (short)(iVar2 / 2);
  *(short *)((int)((u8 *)arg0) + 0x1b98c) = (short)(iVar4 / 2);
  pvVar3 = arg0;
  if (arg0 != (void *)0x0) {
    pvVar3 = (void *)((int)((u8 *)arg0) + 0x38);
  }
  *(void **)((int)((u8 *)arg0) + 0x1b9c8) = pvVar3;
  iVar2 = (*(s32 *)(target_02202600+0x2dc)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b9dc) = (*(u32 *)(target_02202600+0x2d8));
  *(int *)((int)((u8 *)arg0) + 0x1b9e0) = iVar2;
  iVar2 = (*(s32 *)(target_02202600+0x2d4)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b9f4) = (*(u32 *)(target_02202600+0x2d0));
  *(int *)((int)((u8 *)arg0) + 0x1b9f8) = iVar2;
  iVar2 = (*(s32 *)(target_02202600+0x2cc)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b9e4) = (*(u32 *)(target_02202600+0x2c8));
  *(int *)((int)((u8 *)arg0) + 0x1b9e8) = iVar2;
  iVar2 = (*(s32 *)(target_02202600+0x2c4)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b9fc) = (*(u32 *)(target_02202600+0x2c0));
  *(int *)((int)((u8 *)arg0) + 0x1ba00) = iVar2;
  iVar2 = (*(s32 *)(target_02202600+0x2bc)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1ba04) = (*(u32 *)(target_02202600+0x2b8));
  *(int *)((int)((u8 *)arg0) + 0x1ba08) = iVar2;
  iVar2 = (*(s32 *)(target_02202600+0x59c)) + -0x70;
  *(undefined4 *)((int)((u8 *)arg0) + 0x1b9ec) = (*(u32 *)(target_02202600+0x598));
  *(int *)((int)((u8 *)arg0) + 0x1b9f0) = iVar2;
  *(byte *)((int)((u8 *)arg0) + 0x1b991) = *(byte *)((int)((u8 *)arg0) + 0x1b991) | 8;
  iVar4 = 0x100 - *(int *)((int)((u8 *)arg0) + 0x1dd54);
  iVar2 = 0xc0 - *(int *)((int)((u8 *)arg0) + 0x1dd58);
  iVar4 = iVar4 + ((uint)(iVar4 >> 2) >> 0x1d);
  iVar2 = iVar2 + ((uint)(iVar2 >> 2) >> 0x1d);
  target_020169b0((void *)((int)((u8 *)arg0) + arg1 * 0xc + 0x1cdd4),
                ((int)(*(int *)((int)((u8 *)arg0) + 0x1dd44) +
                      ((uint)(*(int *)((int)((u8 *)arg0) + 0x1dd44) >> 2) >> 0x1d)) >> 3) +
                ((iVar4 >> 3) - (iVar4 >> 0x1f) >> 1),
                ((int)(*(int *)((int)((u8 *)arg0) + 0x1dd48) +
                      ((uint)(*(int *)((int)((u8 *)arg0) + 0x1dd48) >> 2) >> 0x1d)) >> 3) +
                ((iVar2 >> 3) - (iVar2 >> 0x1f) >> 1),0,'\x01',0);
  target_021f180c(arg0);
  target_021f2d0c(arg0);
  target_021f311c(arg0);
  target_021f3518(arg0);
  if (*(int *)((int)((u8 *)arg0) + 0x1dd84) == *(int *)((int)((u8 *)arg0) + 0x1dd90)) {
    arg1_00 = 0xce;
  }
  else {
    arg1_00 = 0xcb;
  }
  if (*(int *)((int)((u8 *)arg0) + 0x1dd84) == *(int *)((int)((u8 *)arg0) + 0x1dd94)) {
    arg1_01 = 0xd2;
  }
  else {
    arg1_01 = 0xcf;
  }
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0xb550),arg1_00);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0xb6c0),arg1_01);
  (**(code **)(*(int *)((int)((u8 *)arg0) + 0xb488) + 0xc))((int *)((int)((u8 *)arg0) + 0xb488),0x4000);
  (**(code **)(*(int *)((int)((u8 *)arg0) + 0xb5f8) + 0xc))((int *)((int)((u8 *)arg0) + 0xb5f8),0x4000);
  *(undefined1 *)((int)((u8 *)arg0) + 0x1cd9e) = 1;
  return;
}

