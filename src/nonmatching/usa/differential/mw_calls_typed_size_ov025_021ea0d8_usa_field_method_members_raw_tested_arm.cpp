/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define SetSceneLayerParams target_02008ddc
#define LoadSceneResourceMemory target_0200b1c0
#define SetWidgetSpritePriority target_0200a90c
#define SetControlVisibility target_0200ea20
/* NAMES END */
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
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" u32 LoadPaletteFromBuffer(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021a0ae4[];
extern "C" u8 target_021a0b34[];
extern "C" u8 target_021a0b70[];
extern "C" u8 target_021f098c[];
extern "C" u8 target_021f0a4c[];
extern "C" u8 target_021f1858[];
extern "C" u8 target_021f3310[];
extern "C" void SetSceneLayerParams(...);
extern "C" void SetWidgetSpritePriority(...);
extern "C" void SetSpriteAnimationIndex(...);
extern "C" void LoadSceneResourceMemory(...);
extern "C" void SetControlVisibility(...);
extern "C" void AttachChildToVector_02010eb0(...);
extern "C" void SetSpriteAnimParams(...);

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
    u8 reserved_4230c[8];
    s32 field_42314;
    s32 field_42318;
    u8 reserved_4231c[2988];
    u16 field_42ec8;
    u8 reserved_42eca[22];
    u16 field_42ee0;
    u16 field_42ee2;
    u8 reserved_42ee4[340];
    u16 field_43038;
    u8 reserved_4303a[22];
    u16 field_43050;
    u16 field_43052;
    u8 reserved_43054[340];
    u16 field_431a8;
    u8 reserved_431aa[366];
    u16 field_43318;
    u8 reserved_4331a[366];
    u16 field_43488;
    u8 reserved_4348a[366];
    u16 field_435f8;
    u8 reserved_435fa[366];
    u16 field_43768;
    u8 reserved_4376a[366];
    u16 field_438d8;
    u8 reserved_438da[225];
    u8 field_439bb;
    u8 reserved_439bc[140];
    u16 field_43a48;
    u8 reserved_43a4a[22];
    u16 field_43a60;
    u16 field_43a62;
    u8 reserved_43a64[340];
    u16 field_43bb8;
    u8 reserved_43bba[22];
    u16 field_43bd0;
    u16 field_43bd2;
    u8 reserved_43bd4[340];
    u16 field_43d28;
    u8 reserved_43d2a[2];
    Object_0200ea20 member_43d2c;
    u8 reserved_43d2d[363];
    u16 field_43e98;
    u8 reserved_43e9a[1470];
    u16 field_44458;
    u8 reserved_4445a[2950];
    u8 field_44fe0;
    u8 reserved_44fe1[12];
    u8 field_44fed;
};
extern "C" void ov025_021ea0d8_usa_field_method_members_raw(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  void *arg0_00;
  int iVar2;
  
  LoadSceneResourceMemory((void *)((u32)target_021a0b70),0x10,(uint *)((u32)target_021f1858),0,'\x01');
  LoadSceneResourceMemory((void *)((u32)target_021a0b70),0x20,(uint *)((u32)target_021f3310),0,'\x01');
  iVar1 = GetSpriteShapeSizeIndex(0x14);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f098c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f098c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x18);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f0a4c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x28);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021f0a4c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x14);
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  iVar2 = 0;
  **(undefined2 **)(iVar1 * 0xc + 0x21a0a70) = 0;
  do {
    iVar1 = iVar2 * 0x170;
    arg0_00 = (void *)((int)((u8 *)arg0) + iVar1 + 0x4290c);
    SetSpriteAnimParams(arg0_00,owner->field_42304,owner->field_42308,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42a78) = 0x28;
    SetSpriteAnimationIndex((void *)((int)((u8 *)arg0_00) + 200),1);
    *(short *)((int)((u8 *)arg0) + iVar1 + 0x42920) = (short)(iVar2 << 4) + 0x70;
    iVar2 = iVar2 + 1;
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 + 0x42922) = 99;
  } while (iVar2 < 3);
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x42d5c),owner->field_42304,
                owner->field_42308,0);
  owner->field_42ec8 = 0x28;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x42e24),0x1c);
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x43a4c),owner->field_42304,
                owner->field_42308,0);
  owner->field_43bb8 = 0x28;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x43b14),0x16);
  owner->field_43a60 = 0x30;
  owner->field_43a62 = 0x14;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x43bbc),owner->field_42304,
                owner->field_42308,0);
  owner->field_43d28 = 0x28;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x43c84),0x17);
  owner->field_43bd0 = 0x60;
  owner->field_43bd2 = 0x15;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x42ecc),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43038 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x42f94),4);
  owner->field_42ee0 = 0;
  owner->field_42ee2 = 0;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x4303c),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_431a8 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x43104),0xd);
  owner->field_43050 = 0x7c;
  owner->field_43052 = 0x40;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x431ac),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43318 = 0x18;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x4331c),owner->field_42304,
                owner->field_42308,0);
  owner->field_43488 = 0x28;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x4348c),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_435f8 = 0x18;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x435fc),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43768 = 0x18;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x4376c),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_438d8 = 0x18;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x438dc),owner->field_422f4,
                owner->field_422f8,0);
  owner->field_43a48 = 0x18;
  owner->field_439bb = owner->field_439bb & 0xfe | 1;
  SetWidgetSpritePriority((void *)((int)((u8 *)arg0) + 0x439a4));
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x43d2c),owner->field_42304,
                owner->field_42308,0);
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x43df4),0x15);
  owner->field_43e98 = 0x28;
  owner->member_43d2c.method_0200ea20((s32)(0));
  iVar1 = 0;
  do {
    iVar2 = iVar1 * 0x170;
    SetSpriteAnimParams((void *)((int)((u8 *)arg0) + iVar2 + 0x442ec),owner->field_42314,
                  owner->field_42318,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar2 + 0x44458) = 0x28;
    SetControlVisibility((void *)((int)((u8 *)arg0) + iVar2 + 0x442ec),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 9);
  owner->field_44458 = 0x18;
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x4290c));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x445cc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4473c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x448ac));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44a1c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44b8c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44cfc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44e6c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x42d5c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43a4c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43bbc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x42ecc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4348c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x435fc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x431ac));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4331c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4303c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4376c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x438dc));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x43d2c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4445c));
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x442ec));
  (*(u32 *)(target_020c94f4+0x30)) = 7;
  (*(u32 *)(target_020c94f4+0x158)) = 7;
  (*(u32 *)(target_020c94f4+0x68)) = 1;
  (*(u32 *)(target_020c94f4+0x6c)) = 1;
  (*(u32 *)(target_020c94f4+0x190)) = 1;
  (*(u32 *)(target_020c94f4+0x194)) = 1;
  (*(u32 *)(target_020c94f4+0x24)) = 1;
  SetSceneLayerParams((void *)((u32)target_021a0ae4),3,0);
  (*(u32 *)(target_020c94f4+0x14c)) = 1;
  SetSceneLayerParams((void *)((u32)target_021a0b34),3,0);
  owner->field_44fe0 = 0;
  owner->field_44fed = 0;
  return;
}

