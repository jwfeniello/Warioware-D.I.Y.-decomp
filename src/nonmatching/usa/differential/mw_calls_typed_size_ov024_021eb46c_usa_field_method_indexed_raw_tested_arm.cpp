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
extern "C" u8 target_021a0af8[];
extern "C" u8 target_021a0b48[];
extern "C" u8 target_021a0b70[];
extern "C" u8 target_021f04b8[];
extern "C" u8 target_021f18a0[];
extern "C" u8 target_021f2df0[];
extern "C" u8 target_021fef20[];
extern "C" void target_02005bb0(...);
extern "C" void target_02008ddc(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200b1c0(...);
extern "C" void target_0200ea20(...);
extern "C" void target_02010eb0(...);
extern "C" void target_020118bc(...);
extern "C" void target_021eed68(...);
extern "C" void target_021ef100(...);
extern "C" void target_021ef180(...);
extern "C" void target_021ef200(...);
extern "C" void target_021ef2e0(...);
extern "C" void target_021ef5f8(...);
extern "C" void target_021ef748(...);
extern "C" void target_021ef77c(...);

struct Object_0200ea20 {
    u8 storage[368];
    void method_0200ea20(s32);
};
struct GameArrays {
    u8 reserved_0[275240];
    Object_0200ea20 items_43328[2];
    u8 reserved_43608[736];
    Object_0200ea20 items_438e8[4];
    u8 reserved_43ea8[736];
    Object_0200ea20 items_44188[2];
};
extern "C" void ov024_021eb46c_usa_field_method_indexed_raw(void *arg0)

{
    GameArrays *owner=(GameArrays *)arg0;
  int iVar1;
  void *arg0_00;
  int iVar2;
  
  target_021eed68(arg0);
  if (*(char *)((int)((u8 *)arg0) + 0x45bc0) == '\0') {
    target_0200b1c0((void *)((u32)target_021a0b70),0x10,(uint *)((u32)target_021f2df0),0,'\0');
    target_0200b1c0((void *)((u32)target_021a0b70),0x20,(uint *)((u32)target_021fef20),0,'\0');
  }
  else {
    target_0200b1c0((void *)((u32)target_021a0b70),0x20,(uint *)((u32)target_021fef20),0,'\0');
  }
  iVar1 = target_02007eb0(0x14);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f18a0),0);
  iVar1 = target_02007eb0(0x24);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f18a0),0);
  if (*(char *)((int)((u8 *)arg0) + 0x45bc1) == '\0') {
    iVar1 = target_02007eb0(0x18);
    target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),
                  *(void **)(*(int *)((int)((u8 *)arg0) + 0x4475c) * 4 + ((u32)target_021f04b8)),0);
  }
  iVar1 = target_02007eb0(0x28);
  target_02007b0c((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),
                *(void **)(*(int *)((int)((u8 *)arg0) + 0x4475c) * 4 + ((u32)target_021f04b8)),0);
  iVar1 = target_02007eb0(0x14);
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  iVar1 = target_02007eb0(0x24);
  iVar2 = 0;
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  *(undefined1 *)((int)((u8 *)arg0) + 0x45bc0) = 0;
  *(undefined1 *)((int)((u8 *)arg0) + 0x45bc1) = 0;
  do {
    iVar1 = iVar2 * 0x170;
    arg0_00 = (void *)((int)((u8 *)arg0) + iVar1 + 0x42d68);
    target_020118bc(arg0_00,*(int *)((int)((u8 *)arg0) + 0x42314),*(int *)((int)((u8 *)arg0) + 0x42318),0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42ed4) = 0x28;
    target_0200aa2c((void *)((int)((u8 *)arg0_00) + 200),0xd);
    *(short *)((int)((u8 *)arg0) + iVar1 + 0x42d7c) = (2 - (short)iVar2) * -0x1a + 0xca;
    iVar2 = iVar2 + 1;
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42d7e) = 0xaa;
  } while (iVar2 < 3);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x42d68),0);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x42ed8),0);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x43048),1);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x431b8),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43324) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43280),0x1d);
  *(undefined2 *)((int)((u8 *)arg0) + 0x431cc) = 0x80;
  *(undefined2 *)((int)((u8 *)arg0) + 0x431ce) = 0x72;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43328),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x433f0),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43494) = 0x28;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43498),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43560),1);
  iVar1 = 0;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43604) = 0x18;
  do {
    owner->items_43328[iVar1].method_0200ea20((s32)(0));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  target_021ef748(arg0,0x72);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43608),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43774) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x436d0),0xc);
  *(undefined2 *)((int)((u8 *)arg0) + 0x4361c) = 0x2a;
  *(undefined2 *)((int)((u8 *)arg0) + 0x4361e) = 0x16;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43778),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x438e4) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43840),0x17);
  *(undefined2 *)((int)((u8 *)arg0) + 0x4378c) = 0xe5;
  *(undefined2 *)((int)((u8 *)arg0) + 0x4378e) = 0xb2;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x438e8),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43a58),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x439b0),9);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43b20),9);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43a54) = 0x28;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43bc4) = 0x28;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43bc8),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43d38),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43c90),0x10);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43e00),0x10);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43d34) = 0x18;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43ea4) = 0x18;
  iVar1 = 0;
  do {
    owner->items_438e8[iVar1].method_0200ea20((s32)(0));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  target_021ef77c(arg0,0x280);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43ea8),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x44014) = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43f70),0x18);
  *(undefined2 *)((int)((u8 *)arg0) + 0x43ebc) = 0x80;
  *(undefined2 *)((int)((u8 *)arg0) + 0x43ebe) = 0x7a;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x43ea8),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x44018),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x44184) = 0x28;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x44018),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x44188),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x44250),0xb);
  *(undefined2 *)((int)((u8 *)arg0) + 0x442f4) = 0x18;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x442f8),*(int *)((int)((u8 *)arg0) + 0x42314),
                *(int *)((int)((u8 *)arg0) + 0x42318),0);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x443c0),0xb);
  iVar1 = 0;
  *(undefined2 *)((int)((u8 *)arg0) + 0x44464) = 0x28;
  do {
    owner->items_44188[iVar1].method_0200ea20((s32)(0));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x44468),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x445d4) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x44530),0xc);
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x44468),0);
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x438e8));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44018));
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44188));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x431b8));
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43328));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43608));
  iVar1 = 0;
  do {
    target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x42d68));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43778));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43ea8));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44468));
  target_020118bc((void *)((int)((u8 *)arg0) + 0x445d8),*(int *)((int)((u8 *)arg0) + 0x42304),
                *(int *)((int)((u8 *)arg0) + 0x42308),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x44744) = 0x18;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x445d8),0);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x445d8));
  target_020118bc((void *)((int)((u8 *)arg0) + 0x45bcc),*(int *)((int)((u8 *)arg0) + 0x42324),
                *(int *)((int)((u8 *)arg0) + 0x42328),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x45d38) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x45c94),1);
  *(undefined2 *)((int)((u8 *)arg0) + 0x45be0) = 0x3d;
  *(undefined2 *)((int)((u8 *)arg0) + 0x45be2) = 0xe;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x45bcc),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x45d3c),*(int *)((int)((u8 *)arg0) + 0x42324),
                *(int *)((int)((u8 *)arg0) + 0x42328),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x45ea8) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x45e04),2);
  *(undefined2 *)((int)((u8 *)arg0) + 0x45d50) = 0x80;
  *(undefined2 *)((int)((u8 *)arg0) + 0x45d52) = 0x99;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x45d3c),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x45eac),*(int *)((int)((u8 *)arg0) + 0x42324),
                *(int *)((int)((u8 *)arg0) + 0x42328),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x46018) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x45f74),6);
  *(undefined2 *)((int)((u8 *)arg0) + 0x45ec0) = 0x80;
  *(undefined2 *)((int)((u8 *)arg0) + 0x45ec2) = 0x8e;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x45eac),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x4601c),*(int *)((int)((u8 *)arg0) + 0x42324),
                *(int *)((int)((u8 *)arg0) + 0x42328),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x46188) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x460e4),7);
  *(undefined2 *)((int)((u8 *)arg0) + 0x46030) = 0x4e;
  *(undefined2 *)((int)((u8 *)arg0) + 0x46032) = 0x86;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x4601c),0);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x4618c),*(int *)((int)((u8 *)arg0) + 0x42324),
                *(int *)((int)((u8 *)arg0) + 0x42328),0);
  *(undefined2 *)((int)((u8 *)arg0) + 0x462f8) = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x46254),9);
  *(undefined2 *)((int)((u8 *)arg0) + 0x461a0) = 0xc0;
  *(undefined2 *)((int)((u8 *)arg0) + 0x461a2) = 0x48;
  target_0200ea20((void *)((int)((u8 *)arg0) + 0x4618c),0);
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4618c));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4601c));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x45eac));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x45d3c));
  target_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x45bcc));
  *(undefined4 *)((int)((u8 *)arg0) + 0x44748) = 0;
  (*(u32 *)(target_020c94f4+0x30)) = 7;
  (*(u32 *)(target_020c94f4+0x158)) = 7;
  (*(u32 *)(target_020c94f4+0x68)) = 1;
  (*(u32 *)(target_020c94f4+0x6c)) = 1;
  (*(u32 *)(target_020c94f4+0x190)) = 1;
  (*(u32 *)(target_020c94f4+0x194)) = 1;
  (*(u32 *)(target_020c94f4+0x34)) = 2;
  target_02008ddc((void *)((u32)target_021a0af8),2,0);
  (*(u32 *)(target_020c94f4+0x15c)) = 2;
  target_02008ddc((void *)((u32)target_021a0b48),2,0);
  *(undefined4 *)((int)((u8 *)arg0) + 0x44760) = 0xffffffff;
  *(undefined4 *)((int)((u8 *)arg0) + 0x44764) = 0xffffffff;
  target_021ef100(arg0,-1);
  target_021ef200(arg0,0);
  target_021ef180(arg0,-1);
  target_021ef2e0(arg0,0);
  target_021ef5f8(arg0,1);
  (*(u32 *)(target_020c94f4+0x1e8)) = 0;
  (*(u32 *)(target_020c94f4+0x1e4)) = 0;
  target_02005bb0((void *)((int)((u8 *)arg0) + 0x462fc),0);
  return;
}

