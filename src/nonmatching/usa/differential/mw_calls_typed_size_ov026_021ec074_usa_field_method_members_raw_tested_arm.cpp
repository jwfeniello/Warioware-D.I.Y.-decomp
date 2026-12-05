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
extern "C" s32 target_021eb9c4(...);
extern "C" u8 target_021a2c38[];
extern "C" u8 target_021a2c78[];
extern "C" u8 target_021ec928[];
extern "C" u8 target_021ec9a0[];
extern "C" u8 target_021ec9dc[];
extern "C" u8 target_021ec9e8[];
extern "C" u8 target_021ec9f4[];
extern "C" u8 target_021eca0c[];
extern "C" u8 target_021eca24[];
extern "C" u8 target_021eca30[];
extern "C" u8 target_021eca48[];
extern "C" void target_0200a90c(...);
extern "C" void target_0200aa2c(...);
extern "C" void target_0200ea20(...);
extern "C" void target_020118bc(...);

struct Object_0200ea20 {
    void method_0200ea20(s32);
};
struct MemberLayout {
    u8 reserved_0[271092];
    s32 field_422f4;
    s32 field_422f8;
    u8 reserved_422fc[8];
    s32 field_42304;
    s32 field_42308;
    u8 reserved_4230c[3324];
    u16 field_43008;
    u16 field_4300a;
    u8 reserved_4300c[199];
    u8 field_430d3;
    u8 reserved_430d4[140];
    u16 field_43160;
    u8 reserved_43162[2];
    Object_0200ea20 member_43164;
    u8 reserved_43165[19];
    u16 field_43178;
    u16 field_4317a;
    u8 reserved_4317c[332];
    u16 field_432c8;
    u8 reserved_432ca[6];
    u16 field_432d0;
    u8 reserved_432d2[390];
    u16 field_43458;
    u16 field_4345a;
    u8 reserved_4345c[364];
    u16 field_435c8;
    u16 field_435ca;
    u8 reserved_435cc[364];
    u16 field_43738;
    u16 field_4373a;
    u8 reserved_4373c[364];
    u16 field_438a8;
    u16 field_438aa;
    u8 reserved_438ac[344];
    Object_0200ea20 member_43a04;
    u8 reserved_43a05[355];
    u16 field_43b68;
    u8 reserved_43b6a[6];
    u16 field_43b70;
    u8 reserved_43b72[2];
    Object_0200ea20 member_43b74;
    u8 reserved_43b75[19];
    u16 field_43b88;
    u16 field_43b8a;
    u8 reserved_43b8c[340];
    u16 field_43ce0;
    u8 reserved_43ce2[2];
    Object_0200ea20 member_43ce4;
    u8 reserved_43ce5[19];
    u16 field_43cf8;
    u16 field_43cfa;
    u8 reserved_43cfc[332];
    u16 field_43e48;
    u8 reserved_43e4a[6];
    u16 field_43e50;
    u8 reserved_43e52[2];
    s32 field_43e54;
    s32 field_43e58;
};
extern "C" void ov026_021ec074_usa_field_method_members_raw(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  uint uVar1;
  int iVar2;
  void *pvVar3;
  int iVar4;
  
  iVar2 = 0;
  do {
    pvVar3 = (void *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x425e4);
    target_020118bc(pvVar3,owner->field_42304,owner->field_42308,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x42750) = 0x28;
    target_0200aa2c((void *)((int)((u8 *)pvVar3) + 200),
                  *(short *)(&(*(u8 *)target_021eca24) + owner->field_43e54 * 2));
    iVar4 = owner->field_43e54 * 2;
    target_021eb9c4(pvVar3,(short)((uint)(((int)*(short *)(&(*(u8 *)target_021eca30) + iVar4) * (iVar2 + -1)
                                              + 0x80) * 0x10000) >> 0x10),
                        *(short *)(&(*(u8 *)target_021ec928) + iVar4));
    iVar2 = iVar2 + 1;
  } while (iVar2 < 3);
  iVar2 = 0;
  do {
    iVar4 = iVar2 * 0x170;
    pvVar3 = (void *)((int)((u8 *)arg0) + iVar4 + 0x42a34);
    target_020118bc(pvVar3,owner->field_42304,owner->field_42308,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar4 + 0x42ba0) = 0x28;
    *(short *)((int)((u8 *)arg0) + iVar4 + 0x42a48) = (short)iVar2 * 0x3d + 0x24;
    *(undefined2 *)((int)((u8 *)arg0) + iVar4 + 0x42a4a) = 0xab;
    target_0200aa2c((void *)((int)((u8 *)pvVar3) + 200),
                  *(short *)(&(*(u8 *)target_021ec9dc) + owner->field_43e54 * 2));
    iVar2 = iVar2 + 1;
  } while (iVar2 < 4);
  target_020118bc((void *)((int)((u8 *)arg0) + 0x42ff4),owner->field_42304,
                owner->field_42308,0);
  owner->field_43160 = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x430bc),
                *(short *)(&(*(u8 *)target_021ec9e8) + owner->field_43e54 * 2));
  owner->field_43008 = 0x80;
  owner->field_4300a = 0x9e;
  owner->field_430d3 = owner->field_430d3 & 0xfc | 1;
  target_0200a90c((void *)((int)((u8 *)arg0) + 0x430bc));
  iVar2 = 0;
  do {
    pvVar3 = (void *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x43724);
    target_020118bc(pvVar3,owner->field_422f4,owner->field_422f8,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x43890) = 0x18;
    *(byte *)((int)((u8 *)pvVar3) + 0xdf) = *(byte *)((int)((u8 *)pvVar3) + 0xdf) & 0xfc | 1;
    target_0200a90c((void *)((int)((u8 *)pvVar3) + 200));
    iVar2 = iVar2 + 1;
    *(undefined1 *)((int)((u8 *)pvVar3) + 0xde) = 0xf;
  } while (iVar2 < 2);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x437ec),
                *(short *)(&(*(u8 *)target_021eca0c) + owner->field_43e54 * 2));
  owner->field_43738 = 8;
  owner->field_4373a = 0x5c;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4395c),
                *(short *)(&(*(u8 *)target_021eca0c) + owner->field_43e54 * 2));
  owner->field_438a8 = 0xf8;
  owner->field_438aa = 0x5c;
  iVar2 = 0;
  do {
    pvVar3 = (void *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x43444);
    target_020118bc(pvVar3,owner->field_422f4,owner->field_422f8,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar2 * 0x170 + 0x435b0) = 0x18;
    *(byte *)((int)((u8 *)pvVar3) + 0xdf) = *(byte *)((int)((u8 *)pvVar3) + 0xdf) & 0xfc | 1;
    target_0200a90c((void *)((int)((u8 *)pvVar3) + 200));
    iVar2 = iVar2 + 1;
  } while (iVar2 < 2);
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4350c),
                *(short *)(&(*(u8 *)target_021ec9a0) + owner->field_43e54 * 2));
  owner->field_43458 = 0x78;
  owner->field_4345a = 0xa3;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4367c),
                *(short *)(&(*(u8 *)target_021ec9a0) + owner->field_43e54 * 2));
  owner->field_435c8 = 0x88;
  owner->field_435ca = 0xa3;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43a04),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43b70 = 0x18;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43acc),
                *(short *)(&(*(u8 *)target_021ec9f4) + owner->field_43e54 * 2));
  owner->field_43b68 = owner->field_43b68 & 0xf3ff | 0x400;
  owner->member_43a04.method_0200ea20((s32)(0));
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43164),owner->field_42304,
                owner->field_42308,0);
  owner->field_432d0 = 0x28;
  target_0200aa2c((void *)((int)((u8 *)arg0) + 0x4322c),
                *(short *)(&(*(u8 *)target_021eca48) + owner->field_43e54 * 2));
  owner->field_432c8 = owner->field_432c8 & 0xf3ff;
  owner->field_43178 = 0x80;
  owner->field_4317a = 0x50;
  owner->member_43164.method_0200ea20((s32)(0));
  if (owner->field_43e58 == -1) goto code_r0x021ec5d4;
  target_020118bc((void *)((int)((u8 *)arg0) + 0x43b74),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43ce0 = 0x18;
  uVar1 = *(uint *)((int)((u8 *)arg0) + 0x43e58);
  if (uVar1 < 2) {
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43c3c),(short)uVar1);
  }
  else if (uVar1 == 2) {
    switch((*(s32 *)target_021a2c78)) {
    case 9:
      break;
    case 10:
      break;
    case 0xb:
      break;
    case 0xc:
      break;
    case 0xd:
      break;
    default:
      target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43c3c),7);
      goto code_r0x021ec5ac;
    }
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43c3c),
                  (short)((uint)(((*(s32 *)target_021a2c78) + -7) * 0x10000) >> 0x10));
  }
code_r0x021ec5ac:
  owner->field_43b88 = 0x80;
  owner->field_43b8a = 0x10;
  owner->member_43b74.method_0200ea20((s32)(0));
code_r0x021ec5d4:
  if ((*(s32 *)target_021a2c38) == 7) {
    target_020118bc((void *)((int)((u8 *)arg0) + 0x43ce4),owner->field_42304,
                  owner->field_42308,0);
    owner->field_43e50 = 0x28;
    target_0200aa2c((void *)((int)((u8 *)arg0) + 0x43dac),0x1d);
    owner->field_43e48 = owner->field_43e48 & 0xf3ff;
    owner->field_43cf8 = 0xf4;
    owner->field_43cfa = 0xc;
    owner->member_43ce4.method_0200ea20((s32)(1));
  }
  return;
}

