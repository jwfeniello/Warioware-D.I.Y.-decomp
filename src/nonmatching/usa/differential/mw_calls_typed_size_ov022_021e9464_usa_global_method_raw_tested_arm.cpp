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
extern "C" s32 target_02007eb0(...);
extern "C" u32 target_02007b0c(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021ed7f0[];
extern "C" u8 target_021ed8d4[];
extern "C" u8 target_022180ac[];
extern "C" u8 target_0221a974[];
extern "C" void target_02005bb0(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200b1c0(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02010eb0(...);
extern "C" void target_020118bc(...);
extern "C" void target_021eb180(...);
extern "C" void target_021eb1f8(...);
extern "C" void target_021eb314(...);

struct Object_021a0b70 {
    void method_0200b1c0(s32, s32, s32, s32);
};
extern "C" Object_021a0b70 target_021a0b70;
extern "C" void ov022_021e9464_usa_global_method_raw(void *arg0)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  
  target_021eb314((int)arg0);
  (*(u32 *)(target_020c94f4+0x118)) = 2;
  (*(u32 *)(target_020c94f4+0x11c)) = 0x16;
  (*(u32 *)(target_020c94f4+0x12c)) = 0;
  (*(u32 *)(target_020c94f4+0x240)) = 2;
  (*(u32 *)(target_020c94f4+0x244)) = 0x16;
  (*(u32 *)(target_020c94f4+0x254)) = 0;
  (*(u32 *)(target_020c94f4+0x64)) = 0;
  (*(u32 *)(target_020c94f4+0x6c)) = 1;
  (*(u32 *)(target_020c94f4+0x18c)) = 0;
  (*(u32 *)(target_020c94f4+0x194)) = 1;
  target_021a0b70.method_0200b1c0((s32)(0x10), (s32)((uint *)((u32)target_022180ac)), (s32)(0), (s32)('\x01'));
  target_021a0b70.method_0200b1c0((s32)(0x20), (s32)((uint *)((u32)target_0221a974)), (s32)(0), (s32)('\x01'));
  iVar1 = target_02007eb0(0x14);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021ed7f0),0);
  iVar1 = target_02007eb0(0x24);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021ed7f0),0);
  iVar1 = target_02007eb0(0x18);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021ed8d4),0);
  iVar1 = target_02007eb0(0x28);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021ed8d4),0);
  iVar1 = target_02007eb0(0x14);
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  iVar1 = target_02007eb0(0x24);
  iVar3 = 0;
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  do {
    iVar1 = iVar3 * 0x170;
    pvVar2 = (void *)((int)((u8 *)arg0) + iVar1 + 0x42d34);
    target_020118bc(pvVar2,*(int *)((int)((u8 *)arg0) + 0x42304),*(int *)((int)((u8 *)arg0) + 0x42308),0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42ea0) = 0x28;
    target_0200aa2c((void *)((int)((u8 *)pvVar2) + 200),2);
    *(short *)((int)((u8 *)arg0) + iVar1 + 0x42d48) = (short)iVar3 * 0x17 + 0x69;
    iVar3 = iVar3 + 1;
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42d4a) = 0x28;
  } while (iVar3 < 3);
  iVar1 = 0;
  do {
    pvVar2 = (void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43184);
    target_020118bc(pvVar2,*(int *)((int)((u8 *)arg0) + 0x42304),*(int *)((int)((u8 *)arg0) + 0x42308),0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x432f0) = 0x28;
    target_0200aa2c((void *)((int)((u8 *)pvVar2) + 200),0xc);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  iVar1 = 0;
  do {
    target_020118bc((void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43744),*(int *)((int)((u8 *)arg0) + 0x422f4),
                  *(int *)((int)((u8 *)arg0) + 0x422f8),0);
    target_0200ea20((void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43744),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4380c),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x438b0) = 0x18;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43758) = 0x32;
  *(undefined2 *)((int)((u8 *)arg0) + 0x4375a) = 0x32;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43a20) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4397c),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x438c8) = 0xaf;
  *(undefined2 *)((int)((u8 *)arg0) + 0x438ca) = 0x78;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43aec),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43b90) = 0x28;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43a38) = 0x20;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43a3a) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43c5c),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43d00) = 0x28;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43ba8) = 0xd2;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43baa) = 0xa5;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43d04),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43e70) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43dcc),0x11);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x43d04),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x442d8),*(int *)((int)((u8 *)arg0) + 0x422f4),
                *(int *)((int)((u8 *)arg0) + 0x422f8),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x44444) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x443a0),0xc);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x442d8),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43e74),*(int *)((int)((u8 *)arg0) + 0x422f4),
                *(int *)((int)((u8 *)arg0) + 0x422f8),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43fe0) = 0x18;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x43e74),0);
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x42d34));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43184));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43744));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43d04));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x442d8));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43e74));
  *(undefined1 *)((int)((u8 *)arg0) + 0x43fe4) = 0;
  target_021eb180(arg0,0x3b);
  target_021eb1f8(arg0,0x3e,1,0);
  target_02005bb0((void *)((int)((u8 *)arg0) + 0x411c8),1);
  return;
}

