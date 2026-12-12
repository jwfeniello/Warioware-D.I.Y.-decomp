/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define AttachChildToVector_02010eb0 target_02010eb0
#define FreeHeapLocked target_0200274c
#define GetSpriteShapeSizeIndex target_02007eb0
#define RegisterPaletteFromData target_0200b2f4
#define RegisterTextureFromData target_0200b3cc
#define SetControlVisibility target_0200ea20
#define LoadPaletteFromBuffer target_02007b0c
#define LoadScenePaletteData target_02007bac
#define SetWidgetSpritePriority target_0200a90c
#define LoadSceneResourceMemory target_0200b1c0
#define PlaySoundEffectAlt target_02005bb0
#define LoadSceneBackgroundCharData target_02008a28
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
extern "C" u32 * RegisterPaletteFromData(...);
extern "C" u32 * RegisterTextureFromData(...);
extern "C" u32 LoadPaletteFromBuffer(...);
extern "C" u32 LoadScenePaletteData(...);
extern "C" u8 target_020c94f4[];
extern "C" u8 target_021a0a6c[];
extern "C" u8 target_021a0b70[];
extern "C" u8 target_021eee54[];
extern "C" u8 target_021eef14[];
extern "C" u8 target_021ff258[];
extern "C" u8 target_02200440[];
extern "C" u8 target_02202ce4[];
extern "C" u8 target_0220d828[];
extern "C" u8 target_0220db08[];
extern "C" u8 target_0220ddc0[];
extern "C" u8 target_0220e0b8[];
extern "C" u8 target_0220e490[];
extern "C" u8 target_0220ea80[];
extern "C" void FreeHeapLocked(...);
extern "C" void PlaySoundEffectAlt(...);
extern "C" void LoadSceneBackgroundCharData(...);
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
    u8 reserved_0[271100];
    s32 field_422fc;
    s32 field_42300;
    s32 field_42304;
    s32 field_42308;
    s32 field_4230c;
    s32 field_42310;
    s32 field_42314;
    s32 field_42318;
    s32 field_4231c;
    s32 field_42320;
    s32 field_42324;
    s32 field_42328;
    u8 reserved_4232c[10220];
    Object_0200ea20 member_44b18;
    u8 reserved_44b19[19];
    u16 field_44b2c;
    u16 field_44b2e;
    u8 reserved_44b30[332];
    u16 field_44c7c;
    u8 reserved_44c7e[6];
    u16 field_44c84;
    u8 reserved_44c86[22];
    u16 field_44c9c;
    u16 field_44c9e;
    u8 reserved_44ca0[332];
    u16 field_44dec;
    u8 reserved_44dee[6];
    u16 field_44df4;
    u8 reserved_44df6[22];
    u16 field_44e0c;
    u16 field_44e0e;
    u8 reserved_44e10[340];
    u16 field_44f64;
    u8 reserved_44f66[2];
    Object_0200ea20 member_44f68;
    u8 reserved_44f69[355];
    u16 field_450cc;
    u8 reserved_450ce[6];
    u16 field_450d4;
    u8 reserved_450d6[3926];
    Object_0200ea20 member_4602c;
    u8 reserved_4602d[363];
    u16 field_46198;
};
extern "C" void ov021_021ec50c_usa_field_method_members_raw(void *arg0)

{
    MemberLayout *owner=(MemberLayout *)arg0;
  int iVar1;
  uint *puVar2;
  int iVar3;
  void *pvVar4;
  
  (*(u32 *)(target_020c94f4+0x68)) = 0;
  (*(u32 *)(target_020c94f4+0x190)) = 0;
  (*(u32 *)(target_020c94f4+0x30)) = 7;
  (*(u32 *)(target_020c94f4+0x158)) = 7;
  (*(u32 *)(target_020c94f4+0x11c)) = 2;
  (*(u32 *)(target_020c94f4+0x120)) = 4;
  (*(u32 *)(target_020c94f4+0x124)) = 6;
  (*(u32 *)(target_020c94f4+0x128)) = 10;
  (*(u32 *)(target_020c94f4+0x118)) = 1;
  (*(u32 *)(target_020c94f4+0x244)) = 2;
  (*(u32 *)(target_020c94f4+0x248)) = 4;
  (*(u32 *)(target_020c94f4+0x24c)) = 6;
  (*(u32 *)(target_020c94f4+0x250)) = 10;
  (*(u32 *)(target_020c94f4+0x240)) = 1;
  iVar1 = GetSpriteShapeSizeIndex(0x18);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021eee54),0);
  iVar1 = GetSpriteShapeSizeIndex(0x28);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021eee54),0);
  iVar1 = GetSpriteShapeSizeIndex(0x14);
  LoadScenePaletteData((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021eef14),0x40,0,0x20);
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  LoadScenePaletteData((void *)(iVar1 * 0xc + ((u32)target_021a0a6c)),(void *)((u32)target_021eef14),0x40,0,0x20);
  LoadSceneResourceMemory((void *)((u32)target_021a0b70),0x10,(uint *)((u32)target_02200440),0,'\x01');
  LoadSceneResourceMemory((void *)((u32)target_021a0b70),0x20,(uint *)((u32)target_02202ce4),0,'\x01');
  LoadSceneBackgroundCharData(0x35,(uint *)((u32)target_021ff258),0,1);
  if (owner->field_422fc != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x422fc) = 0;
  }
  if (owner->field_42300 != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x42300) = 0;
  }
  puVar2 = RegisterPaletteFromData((void *)((int)((u8 *)arg0) + 0x42304),(uint *)((u32)target_0220d828),0);
  *(uint **)((int)((u8 *)arg0) + 0x422fc) = puVar2;
  puVar2 = RegisterTextureFromData((void *)((int)((u8 *)arg0) + 0x42308),(uint *)((u32)target_0220db08),0);
  *(uint **)((int)((u8 *)arg0) + 0x42300) = puVar2;
  if (owner->field_4230c != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x4230c) = 0;
  }
  if (owner->field_42310 != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x42310) = 0;
  }
  puVar2 = RegisterPaletteFromData((void *)((int)((u8 *)arg0) + 0x42314),(uint *)((u32)target_0220ddc0),0);
  *(uint **)((int)((u8 *)arg0) + 0x4230c) = puVar2;
  puVar2 = RegisterTextureFromData((void *)((int)((u8 *)arg0) + 0x42318),(uint *)((u32)target_0220e0b8),0);
  *(uint **)((int)((u8 *)arg0) + 0x42310) = puVar2;
  (*(u32 *)(target_020c94f4+0x70)) = 3;
  (*(u32 *)(target_020c94f4+0x48)) = 2;
  (*(u32 *)(target_020c94f4+0x170)) = 2;
  iVar1 = 0;
  do {
    iVar3 = iVar1 * 0x170;
    pvVar4 = (void *)((int)((u8 *)arg0) + iVar3 + 0x43138);
    SetSpriteAnimParams(pvVar4,owner->field_42314,owner->field_42318,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x432a4) = 0x28;
    SetSpriteAnimationIndex((void *)((int)((u8 *)pvVar4) + 200),1);
    *(short *)((int)((u8 *)arg0) + iVar3 + 0x4314c) = (short)iVar1 * 0x17 + 0x6a;
    iVar1 = iVar1 + 1;
    *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x4314e) = 0x30;
  } while (iVar1 < 3);
  iVar1 = 0;
  do {
    pvVar4 = (void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43588);
    SetSpriteAnimParams(pvVar4,owner->field_42314,owner->field_42318,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x436f4) = 0x28;
    SetSpriteAnimationIndex((void *)((int)((u8 *)pvVar4) + 200),0xb);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  iVar1 = 0;
  do {
    pvVar4 = (void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43b48);
    SetSpriteAnimParams(pvVar4,owner->field_42304,owner->field_42308,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43cb4) = 0x18;
    SetSpriteAnimationIndex((void *)((int)((u8 *)pvVar4) + 200),0xb);
    *(byte *)((int)((u8 *)pvVar4) + 0xdf) = *(byte *)((int)((u8 *)pvVar4) + 0xdf) & 0xfe | 1;
    SetWidgetSpritePriority((void *)((int)((u8 *)pvVar4) + 200));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  iVar1 = 0;
  do {
    pvVar4 = (void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44108);
    SetSpriteAnimParams(pvVar4,owner->field_42304,owner->field_42308,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44274) = 0x18;
    SetSpriteAnimationIndex((void *)((int)((u8 *)pvVar4) + 200),5);
    SetControlVisibility(pvVar4,0);
    *(byte *)((int)((u8 *)pvVar4) + 0xdf) = *(byte *)((int)((u8 *)pvVar4) + 0xdf) & 0xfe | 1;
    SetWidgetSpritePriority((void *)((int)((u8 *)pvVar4) + 200));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 7);
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x44b18),owner->field_42304,
                owner->field_42308,0);
  owner->field_44c84 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x44be0),6);
  owner->field_44b2c = 0x80;
  owner->field_44b2e = 0x46;
  owner->member_44b18.method_0200ea20((s32)(0));
  owner->field_44c7c = owner->field_44c7c & 0xf3ff | 0x400;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x44c88),owner->field_42304,
                owner->field_42308,0);
  owner->field_44df4 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x44d50),9);
  owner->field_44c9c = 0x80;
  owner->field_44c9e = 0x4d;
  owner->field_44dec = owner->field_44dec & 0xf3ff | 0x400;
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x44df8),owner->field_42314,
                owner->field_42318,0);
  owner->field_44f64 = 0x28;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x44ec0),0x10);
  iVar1 = 0;
  owner->field_44e0c = 0x80;
  owner->field_44e0e = 0x55;
  do {
    SetControlVisibility((void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44c88),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x4602c),owner->field_42304,
                owner->field_42308,0);
  owner->field_46198 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x460f4),1);
  owner->member_4602c.method_0200ea20((s32)(0));
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43138));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43588));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44b18));
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x43b48));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 4);
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x4602c));
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44108));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 7);
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x6bac),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x44c88));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 2);
  SetSpriteAnimParams((void *)((int)((u8 *)arg0) + 0x44f68),owner->field_42304,
                owner->field_42308,0);
  owner->field_450d4 = 0x18;
  SetSpriteAnimationIndex((void *)((int)((u8 *)arg0) + 0x45030),10);
  owner->member_44f68.method_0200ea20((s32)(0));
  owner->field_450cc = owner->field_450cc & 0xf3ff | 0x400;
  AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + 0x44f68));
  if (owner->field_4231c != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x4231c) = 0;
  }
  if (owner->field_42320 != 0) {
    FreeHeapLocked();
    *(undefined4 *)((int)((u8 *)arg0) + 0x42320) = 0;
  }
  puVar2 = RegisterPaletteFromData((void *)((int)((u8 *)arg0) + 0x42324),(uint *)((u32)target_0220ea80),0);
  *(uint **)((int)((u8 *)arg0) + 0x4231c) = puVar2;
  puVar2 = RegisterTextureFromData((void *)((int)((u8 *)arg0) + 0x42328),(uint *)((u32)target_0220e490),0);
  *(uint **)((int)((u8 *)arg0) + 0x42320) = puVar2;
  iVar1 = 0;
  do {
    iVar3 = iVar1 * 0x170;
    SetSpriteAnimParams((void *)((int)((u8 *)arg0) + iVar3 + 0x450d8),owner->field_42324,
                  owner->field_42328,0);
    *(undefined2 *)((int)((u8 *)arg0) + iVar3 + 0x45244) = 0x18;
    SetControlVisibility((void *)((int)((u8 *)arg0) + iVar3 + 0x450d8),0);
    iVar1 = iVar1 + 1;
  } while (iVar1 < 10);
  iVar1 = 0;
  do {
    AttachChildToVector_02010eb0((void *)((int)((u8 *)arg0) + 0x2704),(void *)((int)((u8 *)arg0) + iVar1 * 0x170 + 0x450d8));
    iVar1 = iVar1 + 1;
  } while (iVar1 < 10);
  PlaySoundEffectAlt((void *)((int)((u8 *)arg0) + 0x42890),0);
  return;
}

