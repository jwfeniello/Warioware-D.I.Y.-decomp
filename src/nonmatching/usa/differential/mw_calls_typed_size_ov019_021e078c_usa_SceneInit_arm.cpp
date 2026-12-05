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
struct DispatchSlot2 {
    virtual void method_0();
    virtual void method_1();
    virtual int method_2(...);
};
struct DispatchSlot14 {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual void method_9();
    virtual void method_10();
    virtual void method_11();
    virtual void method_12();
    virtual void method_13();
    virtual int method_14(...);
};
extern "C" s16 target_0200eed4(...);
extern "C" s16 target_0200eeec(...);
extern "C" s32 target_01ff8024(...);
extern "C" s32 target_01ff8540(...);
extern "C" s32 target_01ff863c(...);
extern "C" s32 target_0200604c(...);
extern "C" s32 target_0200aa84(...);
extern "C" s32 target_0201108c(...);
extern "C" s32 target_0202e804(...);
extern "C" s32 target_02030914(...);
extern "C" s32 target_02030a98(...);
extern "C" s32 target_02039dbc(...);
extern "C" s32 target_02046d6c(...);
extern "C" s32 target_022063dc(...);
extern "C" s32 target_02206b60(...);
extern "C" s8 * target_0200c3cc(...);
extern "C" u32 * target_0200b288(...);
extern "C" u32 * target_0200b360(...);
extern "C" u32 target_0200e360(...);
extern "C" u8 target_01ffe200[];
extern "C" u8 target_020c94f4[];
extern "C" u8 target_020ca010[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021a0ad0[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_021a0b0c[];
extern "C" u8 target_021a0b20[];
extern "C" u8 target_021a0b34[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_021a2760[];
extern "C" u8 target_021a2c24[];
extern "C" u8 target_021cb850[];
extern "C" u8 target_02208a3c[];
extern "C" u8 target_02208a7c[];
extern "C" u8 target_02208abc[];
extern "C" u8 target_02208afc[];
extern "C" u8 target_02208b3c[];
extern "C" u8 target_02208b7c[];
extern "C" u8 target_02208bfc[];
extern "C" u8 target_02208c7c[];
extern "C" u8 target_02208d3c[];
extern "C" u8 target_02208e3c[];
extern "C" u8 target_02208f7c[];
extern "C" u8 target_022090bc[];
extern "C" u8 target_022091fc[];
extern "C" u8 target_0220933c[];
extern "C" u8 target_022094bc[];
extern "C" u8 target_0220967c[];
extern "C" u8 target_0220993c[];
extern "C" u8 target_02209c3c[];
extern "C" u8 target_0220b5e0[];
extern "C" u8 target_0220be70[];
extern "C" u8 target_0220c038[];
extern "C" u8 target_0220c2f0[];
extern "C" u8 target_0220c430[];
extern "C" u8 target_0220c570[];
extern "C" u8 target_0220c6f0[];
extern "C" u8 target_0220c870[];
extern "C" u8 target_0220ca30[];
extern "C" u8 target_0220cc30[];
extern "C" u8 target_0220ce70[];
extern "C" u8 target_0220d0f0[];
extern "C" u8 target_0220d3b0[];
extern "C" u8 target_0220d670[];
extern "C" u8 target_0220d9b0[];
extern "C" u8 target_0220e130[];
extern "C" u8 target_0220e930[];
extern "C" u8 target_0220f170[];
extern "C" u8 target_0220f17c[];
extern "C" u8 target_0220f18c[];
extern "C" u8 target_0220f198[];
extern "C" u8 target_0220f1a4[];
extern "C" u8 target_0220f1b4[];
extern "C" u8 target_0220f1c4[];
extern "C" u8 target_0220f1d0[];
extern "C" u8 target_0220f1dc[];
extern "C" u8 target_0220f1e8[];
extern "C" u8 target_0220f1f4[];
extern "C" u8 target_0220f208[];
extern "C" u8 target_0220f218[];
extern "C" u8 target_0220f228[];
extern "C" u8 target_0220f238[];
extern "C" u8 target_0220f248[];
extern "C" u8 target_0220f258[];
extern "C" u8 target_0220f268[];
extern "C" u8 target_0220f278[];
extern "C" u8 target_0220f288[];
extern "C" u8 target_0220f298[];
extern "C" u8 target_0220f2a8[];
extern "C" u8 target_0220f2b4[];
extern "C" u8 target_0220f2c8[];
extern "C" u8 target_0220f2e0[];
extern "C" u8 target_0220f2f4[];
extern "C" u8 target_0220f308[];
extern "C" void target_01ff82f0(...);
extern "C" void target_01ff8398(...);
extern "C" void target_01ff842c(...);
extern "C" void target_01ff8bc4(...);
extern "C" void target_01ff9ccc(...);
extern "C" void target_0200136c(...);
extern "C" void target_02003b50(...);
extern "C" void target_02003e9c(...);
extern "C" void target_02005b84(...);
extern "C" void target_02007f08(...);
extern "C" void target_020085c0(...);
extern "C" void target_020088e0(...);
extern "C" void target_02008ddc(...);
extern "C" void target_02009380(...);
extern "C" void target_02009b20(...);
extern "C" void target_02009bc8(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ac00(...);
extern "C" void target_0200aff0(...);
extern "C" void target_0200c2e0(...);
extern "C" void target_0200d49c(...);
extern "C" void target_0200d730(...);
extern "C" void target_0200d814(...);
extern "C" void target_0200ea20(...);
extern "C" void target_0200f084(...);
extern "C" void target_0200f190(...);
extern "C" void target_0200f388(...);
extern "C" void target_0200f3b4(...);
extern "C" void target_0200f53c(...);
extern "C" void target_0200f558(...);
extern "C" void target_0200f580(...);
extern "C" void target_0200f5a4(...);
extern "C" void target_0200f5e0(...);
extern "C" void target_0200f610(...);
extern "C" void target_0200f640(...);
extern "C" void target_0200f67c(...);
extern "C" void target_0200f8c0(...);
extern "C" void target_02010eb0(...);
extern "C" void target_020114b0(...);
extern "C" void target_020116a4(...);
extern "C" void target_020116e0(...);
extern "C" void target_020118bc(...);
extern "C" void target_02011960(...);
extern "C" void target_02012198(...);
extern "C" void target_02016854(...);
extern "C" void target_02033aa0(...);
extern "C" void target_020343ac(...);
extern "C" void target_02035678(...);
extern "C" void target_02035b5c(...);
extern "C" void target_02037518(...);
extern "C" void target_02038e58(...);
extern "C" void target_02039814(...);
extern "C" void target_0203984c(...);
extern "C" void target_02039934(...);
extern "C" void target_02039d9c(...);
extern "C" void target_02045e50(...);
extern "C" void target_02046ca8(...);
extern "C" void target_021e8338(...);
extern "C" void target_021e9a38(...);
extern "C" void target_021f168c(...);
extern "C" void target_021f18cc(...);
extern "C" void target_021fd270(...);
extern "C" void target_021fd5b0(...);
extern "C" void target_022066d8(...);

extern "C" void ov019_021e078c_usa_SceneInit(undefined *arg0)

{
  byte bVar1;
  short sVar2;
  short sVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined *puVar8;
  
  if ((*(s32 *)target_021a2c24) == 4) {
    target_022066d8(arg0);
  }
  target_02035678(arg0);
  target_0200c2e0(((u32)target_021a2760),0x14);
  target_0200c2e0(((u32)target_021a2760),0x15);
  target_02003b50((undefined *)((u32)target_020c94f4));
  (*(u32 *)(target_020c94f4+0x14)) = 1;
  (*(u32 *)(target_020c94f4+0x4c)) = 1;
  (*(u32 *)(target_020c94f4+0x60)) = 5;
  (*(u32 *)(target_020c94f4+0x13c)) = 2;
  (*(u32 *)(target_020c94f4+0x158)) = 3;
  (*(u32 *)(target_020c94f4+0x170)) = 3;
  (*(u32 *)(target_020c94f4+0x174)) = 2;
  (*(u32 *)(target_020c94f4+0x188)) = 5;
  (*(u32 *)(target_020c94f4+0x70)) = 2;
  target_02003e9c((undefined *)((u32)target_020c94f4));
  target_02009b20(((u32)target_021a0ad0));
  target_02008ddc((undefined *)((u32)target_021a0ad0),3,0);
  target_02008ddc((undefined *)((u32)target_021a0ae4),1,0);
  target_02008ddc((undefined *)((u32)target_021a0af8),1,0);
  target_02008ddc((undefined *)((u32)target_021a0b0c),3,0);
  target_02008ddc((undefined *)((u32)target_021a0b20),2,0);
  target_02008ddc((undefined *)((u32)target_021a0b34),1,0);
  target_02008ddc((undefined *)((u32)target_021a0b5c),2,0);
  target_02009bc8();
  target_0200136c((undefined *)((u32)target_0220f170));
  target_020088e0(0x34,((u32)target_0220f17c),0,1);
  target_02007f08(((u32)target_021a0a6c),0x38,((u32)target_0220f18c),0);
  target_021f168c(arg0,1);
  target_02009380((undefined *)((u32)target_021a0ad0),((u32)target_0220f198),0,0);
  target_0200aff0(0x10,((u32)target_0220f1a4),0,1);
  target_0200aff0(0x20,((u32)target_0220f1b4),0,1);
  puVar4 = (unsigned char *)(target_0200b288((int)(arg0 + 0x24d8),((u32)target_0220f1c4),0));
  *(undefined **)(arg0 + 0x24c8) = puVar4;
  puVar4 = (unsigned char *)(target_0200b360((int)(arg0 + 0x24dc),((u32)target_0220f1d0),0));
  *(undefined **)(arg0 + 0x24cc) = puVar4;
  puVar4 = (unsigned char *)(target_0200b288((int)(arg0 + 0x24e0),((u32)target_0220f1dc),0));
  *(undefined **)(arg0 + 0x24d0) = puVar4;
  puVar4 = (unsigned char *)(target_0200b360((int)(arg0 + 0x24e4),((u32)target_0220f1e8),0));
  *(undefined **)(arg0 + 0x24d4) = puVar4;
  target_020085c0(0x14,0);
  target_020085c0(0x17,0);
  target_020085c0(0x27,0);
  target_020085c0(0x27,1);
  target_01ff8540(arg0 + 0x2500,((u32)target_0220f1f4),0,1);
  target_01ff863c(arg0 + 0x2550,((u32)target_0220f208),0,1);
  target_01ff82f0(arg0 + 0x2898,4,4);
  target_02009380(arg0 + 0x28e8,((u32)target_0220f218),0,0);
  target_02009380(arg0 + 0x28fc,((u32)target_0220f228),0,0);
  target_02009380(arg0 + 0x2910,((u32)target_0220f238),0,0);
  target_02009380(arg0 + 0x2924,((u32)target_0220f248),0,0);
  target_02009380(arg0 + 0x2938,((u32)target_0220f258),0,0);
  target_02009380(arg0 + 0x294c,((u32)target_0220f268),0,0);
  target_02009380(arg0 + 0x2960,((u32)target_0220f278),0,0);
  target_02009380(arg0 + 0x2974,((u32)target_0220f288),0,0);
  target_02009380(arg0 + 0x2988,((u32)target_0220f298),0,0);
  target_0200136c((undefined *)((u32)target_0220f2a8));
  target_01ff8540(arg0 + 0x2528,((u32)target_0220f2b4),0,0);
  target_01ff8540(arg0 + 0x28c0,((u32)target_0220f2c8),0,1);
  target_02009380(arg0 + 0x299c,((u32)target_0220f2e0),0,0);
  target_02009380(arg0 + 0x29b0,((u32)target_0220f2f4),0,0);
  target_02009380(arg0 + 0x29c4,((u32)target_0220f308),0,0);
  target_02035b5c();
  target_0202e804((*(u32 * *)target_021cb850));
  ((DispatchSlot2 *)((arg0 + 0x5db80)))->method_2();
  target_02033aa0(arg0 + 0x5db80,(int)(*(u32 * *)target_021cb850),0x18);
  *(undefined **)(arg0 + 0x5ec60) = arg0 + 0x27390;
  *(undefined4 *)(arg0 + 0x5db90) = 1;
  *(undefined4 *)(arg0 + 0x5db94) = 1;
  *(undefined4 *)(arg0 + 0x5ecfc) = 2;
  target_020343ac(arg0 + 0x5db80);
  ((DispatchSlot2 *)((arg0 + 0x5ed08)))->method_2();
  target_02033aa0(arg0 + 0x5ed08,(int)(*(u32 * *)target_021cb850),0x28);
  iVar5 = target_01ff8024(&(*(u32 *)target_01ffe200));
  target_01ff9ccc(arg0 + 0x2b99c,iVar5);
  *(undefined **)(arg0 + 0x2b99c) = (unsigned char *)((*(u32 * *)target_021cb850));
  arg0[0x2b9c1] = 1;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x29f0,(int)(arg0 + 0x2ac8),((u32)target_0220d9b0),0x1e,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x55e8,(int)(arg0 + 0x56c0),((u32)target_0220cc30),9,(int)puVar4,*(int *)(arg0 + 0x24e0),
                *(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x63b0,(int)(arg0 + 0x6488),((u32)target_022094bc),7,(int)puVar4,*(int *)(arg0 + 0x24d8),
                *(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x6e98,(int)(arg0 + 0x6f70),((u32)target_0220933c),6,(int)puVar4,*(int *)(arg0 + 0x24d8),
                *(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xa9f8,(int)(arg0 + 0xaad0),((u32)target_0220e130),0x20,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xd8d0,(int)(arg0 + 0xd9a8),((u32)target_0220993c),0xc,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xec00,(int)(arg0 + 0xedb0),((u32)target_02208d3c),4,(int)puVar4,*(int *)(arg0 + 0x24d8),
                *(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xf370,(int)(arg0 + 0xf448),((u32)target_02208abc),1,(int)puVar4,*(int *)(arg0 + 0x24d8),
                *(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xf7e8,(int)(arg0 + 0xf8c0),((u32)target_02208c7c),3,(int)puVar4,*(int *)(arg0 + 0x24d8),
                *(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0xfe28,(int)(arg0 + 0xff00),((u32)target_0220967c),0xb,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x10fe8,(int)(arg0 + 0x110c0),((u32)target_022091fc),5,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x117f0,(int)(arg0 + 0x118c8),((u32)target_02208afc),1,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x11a38,(int)(arg0 + 0x11b10),((u32)target_02208b3c),1,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x11c80,(int)(arg0 + 0x11d58),((u32)target_0220c870),7,(int)puVar4,*(int *)(arg0 + 0x24d8)
                ,*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x12768,(int)(arg0 + 0x12840),((u32)target_02209c3c),0x16,(int)puVar4,
                *(int *)(arg0 + 0x24d8),*(int *)(arg0 + 0x24dc),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x147e0,(int)(arg0 + 0x148b8),((u32)target_0220ca30),8,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x15438,(int)(arg0 + 0x15510),((u32)target_0220d670),0xd,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x167c0,(int)(arg0 + 0x16898),((u32)target_0220d0f0),0xb,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x17868,(int)(arg0 + 0x17940),((u32)target_0220c2f0),5,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x18070,(int)(arg0 + 0x185a8),((u32)target_0220e930),0x21,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1b518,(int)(arg0 + 0x1b5f0),((u32)target_0220ce70),10,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1c450,(int)(arg0 + 0x1c528),((u32)target_0220c430),5,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1cc58,(int)(arg0 + 0x1cd30),((u32)target_02208e3c),5,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1d460,(int)(arg0 + 0x1d538),((u32)target_0220c570),6,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1ddd8,(int)(arg0 + 0x1deb0),((u32)target_02208f7c),5,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1e5e0,(int)(arg0 + 0x1e6b8),((u32)target_022090bc),5,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1ede8,(int)(arg0 + 0x1eec0),((u32)target_0220c038),3,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1f540,(int)(arg0 + 0x1f618),((u32)target_0220be70),1,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x20948,(int)(arg0 + 0x20a20),((u32)target_0220c6f0),6,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x1f788,(int)(arg0 + 0x1f978),((u32)target_0220d3b0),0xb,(int)puVar4,
                *(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x215a0,(int)(arg0 + 0x212c0),((u32)target_02208b7c),2,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x21678,(int)(arg0 + 0x22db8),((u32)target_02208a3c),1,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020114b0(arg0 + 0x22f28,(int)(arg0 + 0x23000),((u32)target_02208bfc),2,(int)puVar4,*(int *)(arg0 + 0x24e0)
                ,*(int *)(arg0 + 0x24e4),0);
  target_0200f53c(arg0 + 0x2ac8,0x20);
  target_0200f558(arg0 + 0x2c38,0x20);
  target_0200f640((int)(arg0 + 0x2da8),0x20);
  target_0200f5e0((int)(arg0 + 0x2f18),0x20);
  target_0200f5a4((int)(arg0 + 0x3088),0x20);
  target_0200f5e0((int)(arg0 + 0x31f8),0x20);
  target_0200f5e0((int)(arg0 + 0x3368),0x40);
  target_0200f5e0((int)(arg0 + 0x34d8),0x40);
  target_0200f5e0((int)(arg0 + 0x3648),0x40);
  target_0200f5e0((int)(arg0 + 0x37b8),0x40);
  target_0200f5e0((int)(arg0 + 0x3928),0x40);
  target_0200f67c((int)(arg0 + 15000),0x40);
  target_0200f67c((int)(arg0 + 0x3c08),0x40);
  target_0200f67c((int)(arg0 + 0x3d78),0x40);
  target_0200f67c((int)(arg0 + 0x3ee8),0x40);
  target_0200f610((int)(arg0 + 0x4058),0x40);
  target_0200f610((int)(arg0 + 0x41c8),0x40);
  target_0200f610((int)(arg0 + 0x4338),0x40);
  target_0200f640((int)(arg0 + 0x44a8),0x20);
  target_0200f610((int)(arg0 + 0x4618),0x20);
  target_0200f610((int)(arg0 + 0x4788),0x20);
  target_0200f610((int)(arg0 + 0x48f8),0x20);
  target_0200f610((int)(arg0 + 0x4a68),0x20);
  target_0200f580((int)(arg0 + 0x4bd8),0x20);
  target_0200f580((int)(arg0 + 0x4d48),0x20);
  target_0200f580((int)(arg0 + 0x4eb8),0x20);
  target_0200f8c0(arg0 + 0x5028);
  target_0200f8c0(arg0 + 0x5198);
  target_0200f5e0((int)(arg0 + 0x5308),0x40);
  target_0200f67c((int)(arg0 + 0x5478),0x40);
  iVar5 = target_02206b60();
  target_02011960(arg0 + 0x2c38,iVar5,0);
  *(ushort *)(arg0 + 0x3bfc) = *(ushort *)(arg0 + 0x3bfc) & 0xf3ff | 0xc00;
  *(ushort *)(arg0 + 0x391c) = *(ushort *)(arg0 + 0x391c) & 0xf3ff | 0xc00;
  *(ushort *)(arg0 + 0x3d6c) = *(ushort *)(arg0 + 0x3d6c) & 0xf3ff | 0xc00;
  *(ushort *)(arg0 + 0x3a8c) = *(ushort *)(arg0 + 0x3a8c) & 0xf3ff | 0xc00;
  target_0200ea20(arg0 + 0x2ac8,(uint)((*(s32 *)target_021a2c24) != 4));
  target_0200ea20(arg0 + 0x2c38,(uint)((*(s32 *)target_021a2c24) == 4));
  target_0200ea20(arg0 + 0x4bd8,(uint)((*(s32 *)target_021a2c24) == 4));
  target_0200ea20(arg0 + 0x4d48,(uint)((*(s32 *)target_021a2c24) == 4));
  target_0200ea20(arg0 + 0x4eb8,(uint)((*(s32 *)target_021a2c24) == 4));
  target_02011960(arg0 + 0x5028,0,1);
  target_0200ac00(arg0 + 0x50f0);
  iVar5 = target_022063dc();
  target_0200ea20(arg0 + 0x5308,(uint)(iVar5 == 0));
  *(ushort *)(arg0 + 0x31ec) = *(ushort *)(arg0 + 0x31ec) & 0xf3ff | 0x400;
  *(ushort *)(arg0 + 0x518c) = *(ushort *)(arg0 + 0x518c) & 0xf3ff | 0x400;
  *(ushort *)(arg0 + 0x52fc) = *(ushort *)(arg0 + 0x52fc) & 0xf3ff | 0x400;
  target_0200f53c(arg0 + 0x55e8,0x20);
  iVar5 = (*(s32 *)(target_0220b5e0+0x554)) + -0x70;
  *(undefined4 *)(arg0 + 0x615c) = (*(u32 *)(target_0220b5e0+0x550));
  *(int *)(arg0 + 0x6160) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x54c)) + -0x70;
  *(undefined4 *)(arg0 + 0x6164) = (*(u32 *)(target_0220b5e0+0x548));
  *(int *)(arg0 + 0x6168) = iVar5;
  target_021e9a38(arg0,0);
  target_0200ea20(arg0 + 0x6240,0);
  iVar5 = 4;
  do {
    target_02011960(arg0 + iVar5 * 0x170 + 0x56c0,0,(uint)(iVar5 + -4 == *(int *)(arg0 + 0x2b748)));
    iVar5 = iVar5 + 1;
  } while (iVar5 < 7);
  target_0200f8c0(arg0 + 0x63b0);
  arg0[0x63d0] = arg0[0x63d0] | 0x80;
  target_02011960(arg0 + 0x68d8,0,*(int *)(arg0 + 0x2b748) << 1);
  *(undefined4 *)(arg0 + 0x69cc) = 0;
  target_02011960(arg0 + 0x65f8,0,(uint)(((u8 *)*(u32 * *)target_021cb850)[0xe605] == '\x01'));
  target_0200ea20(arg0 + 0x6d28,0);
  iVar5 = 0;
  arg0[0x6eb8] = arg0[0x6eb8] & 0xdf;
  do {
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    target_0200f388(arg0 + iVar5 * 0x170 + 0x6f70,0x48,8,(int)puVar4,0,0);
    target_0200d49c(arg0 + iVar5 * 0x170 + 0x6f70 + 0x24);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 2);
  target_02011960(arg0 + 0x76a0,0,(*(s32 *)target_021a2c24));
  *(undefined2 *)(arg0 + 0x7cb4) = 0x80;
  *(undefined2 *)(arg0 + 0x7cb6) = 0x60;
  *(undefined2 *)(arg0 + 0x7cba) = 0x60;
  *(undefined2 *)(arg0 + 0x7cbc) = 0x40;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x7cf8) = puVar4;
  iVar5 = (*(s32 *)(target_0220b5e0+0x544)) + -0x70;
  *(undefined4 *)(arg0 + 0x7d0c) = (*(u32 *)(target_0220b5e0+0x540));
  *(int *)(arg0 + 0x7d10) = iVar5;
  target_0201108c((int)(arg0 + 0x7bc8),(int)(arg0 + 0x7ca0),0);
  iVar5 = 0;
  do {
    iVar7 = iVar5 * 0x170;
    puVar8 = arg0 + iVar7 + 0x9468;
    target_020118bc(puVar8,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    target_0200aa2c(puVar8 + 200,0x34);
    *(ushort *)(puVar8 + 0x164) = *(ushort *)(puVar8 + 0x164) & 0xf3ff | 0x800;
    arg0[iVar7 + 0x9524] = 0x34;
    target_0200ea20(puVar8,0);
    bVar1 = puVar8[0x20];
    puVar4 = arg0 + iVar7 + 0x7ed8;
    puVar8[0x20] = bVar1 | 0x80;
    puVar8[0x20] = bVar1 & 0xdf | 0x80;
    target_020118bc(puVar4,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    iVar5 = iVar5 + 1;
    *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xf3ff | 0x800;
    bVar1 = puVar4[0x20];
    puVar4[0x20] = bVar1 | 0x80;
    puVar4[0x20] = bVar1 & 0xef | 0x80;
    puVar4[0x20] = bVar1 & 0xcf | 0x80;
  } while (iVar5 < 0xf);
  target_020118bc(arg0 + 0x7d68,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
  target_0200aa2c(arg0 + 0x7e30,0x4d);
  *(ushort *)(arg0 + 0x7ecc) = *(ushort *)(arg0 + 0x7ecc) & 0xf3ff | 0x800;
  target_0200ea20(arg0 + 0xe978,0);
  target_0200ea20(arg0 + 0xe808,0);
  target_0200d814(arg0 + 0xe82c);
  target_0200d730((int)(arg0 + 0xe82c),0,-1);
  target_0200d730((int)(arg0 + 0xe82c),0x1e,-1);
  arg0[0xe834] = arg0[0xe834] & 0xfe | 1;
  *(undefined2 *)(arg0 + 0xeafc) = 0x88;
  *(undefined2 *)(arg0 + 0xeafe) = 0x3c;
  *(undefined4 *)(arg0 + 0xebb8) = 0x28;
  *(undefined2 *)(arg0 + 0xebbc) = 1;
  arg0[0xebd4] = 1;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0xeb40) = puVar4;
  iVar5 = (*(s32 *)(target_0220b5e0+0x53c)) + -0x70;
  *(undefined4 *)(arg0 + 0xeb44) = (*(u32 *)(target_0220b5e0+0x538));
  *(int *)(arg0 + 0xeb48) = iVar5;
  arg0[0xeb08] = arg0[0xeb08] | 0x20;
  target_02010eb0(arg0 + 0xd8d0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0xd928) = puVar4;
  target_0200ea20(arg0 + 0xd8d0,0);
  arg0[0xd8f0] = arg0[0xd8f0] | 0x80;
  iVar5 = (*(s32 *)(target_0220b5e0+0x534)) + -0x70;
  *(undefined4 *)(arg0 + 0xdbcc) = (*(u32 *)(target_0220b5e0+0x530));
  *(int *)(arg0 + 0xdbd0) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x52c)) + -0x70;
  *(undefined4 *)(arg0 + 0xdd3c) = (*(u32 *)(target_0220b5e0+0x528));
  *(int *)(arg0 + 0xdd40) = iVar5;
  sVar2 = target_0200eed4(arg0 + 0xdb18);
  sVar3 = target_0200eeec(arg0 + 0xdb18);
  target_0200f190(arg0 + 0xdb18,(s16)(sVar2 + -0x58),(int)sVar3,0xf,0x1d,'\x02');
  sVar2 = target_0200eed4(arg0 + 0xdc88);
  sVar3 = target_0200eeec(arg0 + 0xdc88);
  target_0200f190(arg0 + 0xdc88,(s16)(sVar2 + -0x58),(int)sVar3,0xf,0x1d,'\x02');
  iVar5 = 0;
  arg0[0xdb44] = arg0[0xdb44] & 0xfe | 1;
  arg0[0xdcb4] = arg0[0xdcb4] & 0xfe | 1;
  do {
    *(undefined2 *)(arg0 + iVar5 * 0x118 + 0x5ed20 + 0xfe) = 0x18;
    target_0201108c((int)(arg0 + 0xec00),(int)(arg0 + iVar5 * 0x118 + 0x5ed20),0);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0xf);
  iVar5 = 0;
  do {
    target_021fd270(arg0,iVar5,iVar5 + 1);
    target_0200d49c(arg0 + iVar5 * 0x170 + 0xedd4);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 3);
  target_02010eb0(arg0 + 0xec00);
  target_02010eb0(arg0 + 0xec00);
  target_02010eb0(arg0 + 0xec00);
  target_02010eb0(arg0 + 0xec00);
  target_02010eb0(arg0 + 0xec00);
  target_02010eb0(arg0 + 0xecd8);
  arg0[0xec20] = arg0[0xec20] | 0x80;
  arg0[0xecf8] = arg0[0xecf8] | 0x80;
  *(undefined2 *)(arg0 + 0xf6e4) = 0x60;
  *(undefined2 *)(arg0 + 0xf6e6) = 0x40;
  *(undefined2 *)(arg0 + 0xf7cc) = 0x20;
  *(undefined2 *)(arg0 + 0xf7ce) = 0x38;
  *(undefined4 *)(arg0 + 0xf7a0) = 0x28;
  *(undefined2 *)(arg0 + 0xf7a4) = 3;
  arg0[0xf7bc] = 1;
  *(undefined4 *)(arg0 + 0xf7c0) = 2;
  target_02010eb0(arg0 + 0xf370);
  *(undefined2 *)(arg0 + 0xf5cc) = 0x60;
  *(undefined2 *)(arg0 + 0xf5ce) = 0x40;
  *(undefined2 *)(arg0 + 0xf6b4) = 0x20;
  *(undefined2 *)(arg0 + 0xf6b6) = 0x38;
  *(undefined4 *)(arg0 + 0xf688) = 0x28;
  *(undefined2 *)(arg0 + 0xf68c) = 3;
  arg0[0xf6a4] = 1;
  *(undefined4 *)(arg0 + 0xf6a8) = 2;
  *(undefined **)(arg0 + 0xf6bc) = arg0 + 0xfa30;
  *(undefined **)(arg0 + 0xf6c0) = arg0 + 0xf8c0;
  target_02010eb0(arg0 + 0xf370);
  target_0200ea20(arg0 + 0xf370,0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0xf3c8) = puVar4;
  arg0[0xfaec] = 0x34;
  *(undefined2 *)(arg0 + 0xfd24) = 100;
  *(undefined2 *)(arg0 + 0xfd26) = 0x80;
  *(undefined4 *)(arg0 + 0xfde0) = 0x28;
  arg0[0xfdfc] = 1;
  *(undefined4 *)(arg0 + 0xfe00) = 2;
  *(undefined **)(arg0 + 0xfe14) = arg0 + 0xfa30;
  *(undefined **)(arg0 + 0xfe18) = arg0 + 0xf8c0;
  target_02010eb0(arg0 + 0xf7e8);
  target_0200ea20(arg0 + 0xf7e8,0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0xf840) = puVar4;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_0200f3b4(arg0 + 0x101e0,0x58,10,(int)puVar4,(*(s32 *)(target_0220b5e0+0x520)),(*(s32 *)(target_0220b5e0+0x524)) + -0x70);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_0200f3b4(arg0 + 0x10350,0x58,10,(int)puVar4,(*(s32 *)(target_0220b5e0+0x518)),(*(s32 *)(target_0220b5e0+0x51c)) + -0x70);
  iVar5 = (*(s32 *)(target_0220b5e0+0x514)) + -0x70;
  *(undefined4 *)(arg0 + 0x1028c) = (*(u32 *)(target_0220b5e0+0x510));
  *(int *)(arg0 + 0x10290) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x50c)) + -0x70;
  *(undefined4 *)(arg0 + 0x103fc) = (*(u32 *)(target_0220b5e0+0x508));
  *(int *)(arg0 + 0x10400) = iVar5;
  target_0200ea20(arg0 + 0x10630,0);
  *(ushort *)(arg0 + 0x10064) = *(ushort *)(arg0 + 0x10064) & 0xf3ff | 0x800;
  *(undefined2 *)(arg0 + 0x10ee4) = 0x80;
  *(undefined2 *)(arg0 + 0x10ee6) = 0x80;
  *(undefined4 *)(arg0 + 0x10fa0) = 0x28;
  *(undefined2 *)(arg0 + 0x10fa4) = 1;
  arg0[0x10fbc] = 1;
  *(undefined4 *)(arg0 + 0x10fc0) = 2;
  target_02010eb0(arg0 + 0xfe28);
  target_0200ea20(arg0 + 0xfe28,0);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0xfe80) = puVar4;
  iVar5 = (*(s32 *)(target_0220b5e0+0x504)) + -0x70;
  *(undefined4 *)(arg0 + 0xfe84) = (*(u32 *)(target_0220b5e0+0x500));
  *(int *)(arg0 + 0xfe88) = iVar5;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x11040) = puVar4;
  target_0200ea20(arg0 + 0x117f0,0);
  *(ushort *)(arg0 + 0x11a2c) = *(ushort *)(arg0 + 0x11a2c) & 0xf3ff | 0x800;
  *(ushort *)(arg0 + 0x11c74) = *(ushort *)(arg0 + 0x11c74) & 0xf3ff | 0x800;
  iVar5 = 0;
  do {
    iVar7 = iVar5 + 1;
    *(ushort *)(arg0 + iVar5 * 0x170 + 0x15674) =
         *(ushort *)(arg0 + iVar5 * 0x170 + 0x15674) & 0xf3ff | 0x400;
    iVar5 = iVar7;
  } while (iVar7 < 0xd);
  iVar5 = 0;
  do {
    *(short *)(arg0 + iVar5 * 0x118 + 0x1815c) = *(short *)(iVar5 * 0x40 + 0x220ee32) + 5;
    *(undefined2 *)(arg0 + iVar5 * 0x118 + 0x1815e) = *(undefined2 *)(iVar5 * 0x40 + 0x220ee34);
    *(undefined2 *)(arg0 + iVar5 * 0x118 + 0x1821c) = 1;
    *(undefined4 *)(arg0 + iVar5 * 0x118 + 0x18238) = 0;
    target_02010eb0(arg0 + 0x18070);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 4);
  *(ushort *)(arg0 + 0x1b50c) = *(ushort *)(arg0 + 0x1b50c) & 0xf3ff | 0xc00;
  iVar5 = (*(s32 *)(target_0220b5e0+0x23c)) + -0x70;
  *(undefined4 *)(arg0 + 0x1cb74) = (*(u32 *)(target_0220b5e0+0x238));
  *(int *)(arg0 + 0x1cb78) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x3dc)) + -0x70;
  *(undefined4 *)(arg0 + 0x1cb7c) = (*(u32 *)(target_0220b5e0+0x3d8));
  *(int *)(arg0 + 0x1cb80) = iVar5;
  target_02010eb0(arg0 + 0x1c450);
  iVar5 = (*(s32 *)(target_0220b5e0+0x3cc)) + -0x70;
  *(undefined4 *)(arg0 + 0x1db84) = (*(u32 *)(target_0220b5e0+0x3c8));
  *(int *)(arg0 + 0x1db88) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x61c)) + -0x70;
  *(undefined4 *)(arg0 + 0x1db8c) = (*(u32 *)(target_0220b5e0+0x618));
  *(int *)(arg0 + 0x1db90) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x4dc)) + -0x70;
  *(undefined4 *)(arg0 + 0x1dcf4) = (*(u32 *)(target_0220b5e0+0x4d8));
  *(int *)(arg0 + 0x1dcf8) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x74)) + -0x70;
  *(undefined4 *)(arg0 + 0x1dcfc) = (*(u32 *)(target_0220b5e0+0x70));
  *(int *)(arg0 + 0x1dd00) = iVar5;
  target_0200f084(arg0 + 0x1e5e0,0,-0x10,8,'\x04');
  arg0[0x1e60c] = arg0[0x1e60c] & 0xfe;
  target_02010eb0(arg0 + 0x1d460);
  target_02010eb0(arg0 + 0x1d460);
  *(undefined4 *)(arg0 + 0x1f400) = 0;
  *(undefined4 *)(arg0 + 0x1f3ec) = 1;
  *(undefined2 *)(arg0 + 0x1f324) = 0x80;
  *(undefined2 *)(arg0 + 0x1f326) = 0x60;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x1f368) = puVar4;
  iVar5 = (*(s32 *)(target_0220b5e0+0x4cc)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f37c) = (*(u32 *)(target_0220b5e0+0x4c8));
  *(int *)(arg0 + 0x1f380) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x4c4)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f39c) = (*(u32 *)(target_0220b5e0+0x4c0));
  *(int *)(arg0 + 0x1f3a0) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x21c)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f3a4) = (*(u32 *)(target_0220b5e0+0x218));
  *(int *)(arg0 + 0x1f3a8) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x4b4)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f36c) = (*(u32 *)(target_0220b5e0+0x4b0));
  *(int *)(arg0 + 0x1f370) = iVar5;
  *(undefined2 *)(arg0 + 0x1f3e4) = 2;
  bVar1 = arg0[0x1f330];
  arg0[0x1f330] = bVar1 | 0x10;
  arg0[0x1f330] = bVar1 | 0x30;
  target_0201108c((int)(arg0 + 0x1ede8),(int)(arg0 + 0x1f310),1);
  *(undefined4 *)(arg0 + 0x1f518) = 0;
  *(undefined2 *)(arg0 + 0x1f43c) = 0x80;
  *(undefined2 *)(arg0 + 0x1f43e) = 0x60;
  target_0201108c((int)(arg0 + 0x1ede8),(int)(arg0 + 0x1f428),0);
  iVar5 = (*(s32 *)(target_0220b5e0+0x4ac)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f6a4) = (*(u32 *)(target_0220b5e0+0x4a8));
  *(int *)(arg0 + 0x1f6a8) = iVar5;
  iVar5 = (*(s32 *)(target_0220b5e0+0x4a4)) + -0x70;
  *(undefined4 *)(arg0 + 0x1f674) = (*(u32 *)(target_0220b5e0+0x4a0));
  *(int *)(arg0 + 0x1f678) = iVar5;
  arg0[0x1f639] = arg0[0x1f639] | 8;
  *(undefined4 *)(arg0 + 0x1f950) = 0;
  *(undefined2 *)(arg0 + 0x1f874) = 0x80;
  *(undefined2 *)(arg0 + 0x1f876) = 0x68;
  target_02010eb0(arg0 + 0x1f788);
  *(ushort *)(arg0 + 0x2065c) = *(ushort *)(arg0 + 0x2065c) & 0xf3ff | 0x400;
  *(ushort *)(arg0 + 0x207cc) = *(ushort *)(arg0 + 0x207cc) & 0xf3ff | 0x800;
  iVar5 = 0;
  do {
    iVar7 = iVar5 + 1;
    *(ushort *)(arg0 + iVar5 * 0x170 + 0x21424) =
         *(ushort *)(arg0 + iVar5 * 0x170 + 0x21424) & 0xf3ff | 0x400;
    iVar5 = iVar7;
  } while (iVar7 < 2);
  arg0[0x230de] = 0x14;
  iVar5 = (*(s32 *)(target_0220b5e0+0x49c)) + -0x70;
  *(undefined4 *)(arg0 + 0x2305c) = (*(u32 *)(target_0220b5e0+0x498));
  *(int *)(arg0 + 0x23060) = iVar5;
  iVar5 = 0;
  do {
    iVar7 = iVar5 * 0x170;
    target_020118bc(arg0 + iVar7 + 0x21828,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    target_0200aa2c(arg0 + iVar7 + 0x21828 + 200,(short)((uint)((iVar5 + 0x38) * 0x10000) >> 0x10));
    sVar2 = (short)iVar5;
    *(short *)(arg0 + iVar7 + 0x2183c) = sVar2 * 0xb + 0x36;
    *(short *)(arg0 + iVar7 + 0x2183e) = sVar2 * -5 + 0x87;
    *(undefined2 *)(arg0 + iVar7 + 0x21842) = 0xc;
    *(undefined2 *)(arg0 + iVar7 + 0x21844) = 0xc;
    arg0[iVar7 + 0x218e4] = (char)iVar5;
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    *(undefined **)(arg0 + iVar7 + 0x21880) = puVar4;
    iVar6 = (*(s32 *)(target_0220b5e0+0x494)) + -0x70;
    *(undefined4 *)(arg0 + iVar7 + 0x21894) = (*(u32 *)(target_0220b5e0+0x490));
    *(int *)(arg0 + iVar7 + 0x21898) = iVar6;
    iVar6 = (*(s32 *)(target_0220b5e0+0x48c)) + -0x70;
    *(undefined4 *)(arg0 + iVar7 + 0x2189c) = (*(u32 *)(target_0220b5e0+0x488));
    *(int *)(arg0 + iVar7 + 0x218a0) = iVar6;
    iVar6 = (*(s32 *)(target_0220b5e0+0x484)) + -0x70;
    *(undefined4 *)(arg0 + iVar7 + 0x218b4) = (*(u32 *)(target_0220b5e0+0x480));
    *(int *)(arg0 + iVar7 + 0x218b8) = iVar6;
    iVar6 = (*(s32 *)(target_0220b5e0+0x47c)) + -0x70;
    *(undefined4 *)(arg0 + iVar7 + 0x218bc) = (*(u32 *)(target_0220b5e0+0x478));
    *(int *)(arg0 + iVar7 + 0x218c0) = iVar6;
    target_02010eb0(arg0 + 0x21750);
    puVar4 = arg0 + iVar7 + 0x24870;
    target_020118bc(puVar4,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    target_0200aa2c(puVar4 + 200,0xda);
    *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xf3ff | 0x800;
    sVar3 = sVar2 * -0xe + 0x4a;
    *(short *)(arg0 + iVar7 + 0x24884) = sVar2 + 0x5c;
    *(short *)(arg0 + iVar7 + 0x24886) = sVar3;
    puVar4 = arg0 + iVar7 + 0x232e0;
    target_020118bc(puVar4,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    target_0200aa2c(puVar4 + 200,(short)((uint)((iVar5 + 0x38) * 0x10000) >> 0x10));
    puVar8 = arg0 + iVar7 + 0x25e00;
    *(ushort *)(puVar4 + 0x164) = *(ushort *)(puVar4 + 0x164) & 0xf3ff | 0x800;
    *(short *)(arg0 + iVar7 + 0x232f4) = sVar2 + 0x5c;
    *(short *)(arg0 + iVar7 + 0x232f6) = sVar3;
    iVar6 = *(int *)(arg0 + 0x24e4);
    target_020118bc(puVar8,*(int *)(arg0 + 0x24e0),iVar6,0);
    target_0200aa2c(puVar8 + 200,0x2b);
    iVar6 = target_0200aa84(puVar8 + 200);
    *(ushort *)(puVar8 + 0x164) =
         *(ushort *)(puVar8 + 0x164) & 0xfc00 | (0x300 - (short)iVar6) + sVar2 * 4 & 0x3ffU;
    *(ushort *)(puVar8 + 0x164) = *(ushort *)(puVar8 + 0x164) & 0xf3ff | 0x800;
    *(short *)(arg0 + iVar7 + 0x25e14) = sVar2 + 0x34;
    *(short *)(arg0 + iVar7 + 0x25e16) = sVar3;
    target_02010eb0(arg0 + 0x22f28);
    target_02010eb0(arg0 + 0x22f28);
    target_02010eb0(arg0 + 0x22f28);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0xf);
  arg0[0x21824] = 1;
  target_0201108c((int)(arg0 + 0x21678),(int)(arg0 + 0x21750),0);
  iVar5 = 0;
  do {
    iVar7 = iVar5 * 0x170;
    puVar4 = arg0 + iVar7 + 0x27468;
    target_020118bc(puVar4,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    target_0200aa2c(puVar4 + 200,0x79);
    arg0[iVar7 + 0x27524] = (char)iVar5;
    puVar4[0x20] = puVar4[0x20] | 0x80;
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    *(undefined **)(arg0 + iVar7 + 0x274c0) = puVar4;
    target_02010eb0(arg0 + 0x27390);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x28);
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x273e8) = puVar4;
  target_020116a4(arg0 + 0x27390,0);
  arg0[0x273b0] = arg0[0x273b0] & 0xdf | 0x80;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x2b230) = puVar4;
  arg0[0x2b1f9] = arg0[0x2b1f9] & 0xfe | 1;
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  target_02010eb0(arg0 + 0x38);
  iVar5 = target_02046d6c(arg0 + 0x2b424);
  if (iVar5 != 0) {
    target_02039d9c(arg0);
    target_02045e50(arg0 + 0x2ade8);
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    *(undefined **)(arg0 + 0x2ae40) = puVar4;
    target_020118bc(arg0 + 0x2b2b4,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0);
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    ((DispatchSlot14 *)((arg0 + 0x2b2b4)))->method_14(&(*(u8 *)target_02208a7c), puVar4);
    target_0200ea20(arg0 + 0x2b2b4,0);
    arg0[0x2b2cc] = 1;
    target_02046ca8(arg0 + 0x2b424,*(int *)(arg0 + 0x24e0),*(int *)(arg0 + 0x24e4),0,0x7a);
    puVar4 = arg0;
    if (arg0 != (undefined *)0x0) {
      puVar4 = arg0 + 0x38;
    }
    *(undefined **)(arg0 + 0x2b47c) = puVar4;
    *(undefined **)(arg0 + 0x2b53c) = arg0 + 0x2b1d8;
    *(undefined **)(arg0 + 0x2b540) = arg0 + 0xedc;
    *(undefined **)(arg0 + 0x2b544) = arg0 + 0x2b2b4;
    *(undefined **)(arg0 + 0x2b548) = arg0 + 0x2ade8;
    *(undefined **)(arg0 + 0x2b538) = arg0 + 0x19c;
    *(undefined **)(arg0 + 0x2b534) = arg0 + 0x299c;
    *(undefined2 *)(arg0 + 0x2b4fc) = 0x280;
    iVar5 = (*(s32 *)(target_0220b5e0+0x474)) + -0x70;
    *(undefined4 *)(arg0 + 0x2b704) = (*(u32 *)(target_0220b5e0+0x470));
    *(int *)(arg0 + 0x2b708) = iVar5;
  }
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  *(undefined **)(arg0 + 0x90) = puVar4;
  puVar4 = arg0;
  if (arg0 != (undefined *)0x0) {
    puVar4 = arg0 + 0x38;
  }
  target_020116e0(arg0 + 0x38,(int)puVar4);
  target_020116a4(arg0 + 0x38,0);
  target_0200ea20(arg0 + 0x29f0,1);
  target_0200ea20(arg0 + 0x55e8,1);
  target_0200ea20(arg0 + 0x63b0,1);
  target_0200ea20(arg0 + 0x6e98,1);
  target_0200ea20(arg0 + 0xec00,1);
  target_0200ea20(arg0 + 0xedc,1);
  target_0200ea20(arg0 + 0x2b424,1);
  target_02038e58(arg0,0,'\0',1);
  if ((*(s32 *)target_021a2c24) != 3) {
    puVar4 = (unsigned char *)(target_0200c3cc(((u32)target_021a2760),0x15001c));
    target_02039814(arg0,(int)puVar4);
  }
  target_0203984c((int)arg0);
  target_02039934((int)arg0);
  target_0200ea20(arg0 + 0xd4c,0);
  *(undefined2 *)(arg0 + 0x2b88c) = 0;
  target_01ff82f0(arg0 + 0x2b878,0x20,0x18);
  target_01ff8398(arg0 + 0x2b878,0);
  *(undefined4 *)(arg0 + 0x2b890) = 0x20;
  *(undefined4 *)(arg0 + 0x2b894) = 0xe0;
  *(undefined4 *)(arg0 + 0x2b898) = 0x20;
  *(undefined4 *)(arg0 + 0x2b89c) = 0xa0;
  iVar5 = target_02030914((*(u32 * *)target_021cb850));
  if (iVar5 == 0) {
    target_01ff842c(arg0 + 0x2b878,0x20,0x20,0xc0,0x80,0xe);
  }
  else {
    target_01ff8bc4(arg0 + 0x2b878,(u8 *)(*(u32 * *)target_021cb850) + 0x100);
  }
  target_02016854(arg0 + 0x2b978,(int)(arg0 + 0x2b878),0x17,1);
  target_02016854(arg0 + 0x2b984,(int)(arg0 + 0x2b878),0x27,1);
  target_02016854(arg0 + 0x2b990,(int)(arg0 + 0x2b8f8),0x37,1);
  target_02037518((int)(arg0 + 0x73c0));
  target_021f18cc((int)arg0);
  target_021fd5b0(arg0,1,1,0);
  iVar5 = target_02039dbc();
  if (iVar5 != 0) {
    target_02005b84((int)(arg0 + 0x29e8),0x168);
  }
  target_0200e360(arg0 + 0x3088);
  target_0200e360(arg0 + 0x31f8);
  iVar5 = target_02030a98((int)(*(u32 * *)target_021cb850));
  if (iVar5 == 0) {
    target_021e8338(arg0,(undefined *)0x0);
  }
  target_0200604c((undefined *)((u32)target_020ca010),0x1e);
  target_02012198(arg0 + 0x2b1d8,1,0x10,1,'\x01');
  *(undefined4 *)(arg0 + 0x2b28c) = 0;
  *(undefined4 *)(arg0 + 0x2b290) = 0;
  iVar5 = target_02039dbc();
  if (iVar5 != 0) {
    target_02005b84((int)(arg0 + 0x29e8),0x168);
  }
  return;
}

