/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFromBuffer target_02007b0c
#define gPalettes target_021a0a6c
#define SetSceneLayerParams target_02008ddc
#define LoadSceneResourceMemory target_0200b1c0
#define gMainBg1 target_021a0ae4
#define gSubBg1 target_021a0b34
#define SetWidgetSpritePriority target_0200a90c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned short undefined2;
extern "C" s32 GetSpriteShapeSizeIndex(...);
extern "C" u32 LoadPaletteFromBuffer(...);
extern "C" u8 gScreens[];
extern "C" u8 gPalettes[];
extern "C" u8 gMainBg1[];
extern "C" u8 gSubBg1[];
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
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)gPalettes)),(void *)((u32)target_021f098c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x24);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)gPalettes)),(void *)((u32)target_021f098c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x18);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)gPalettes)),(void *)((u32)target_021f0a4c),0);
  iVar1 = GetSpriteShapeSizeIndex(0x28);
  LoadPaletteFromBuffer((void *)(iVar1 * 0xc + ((u32)gPalettes)),(void *)((u32)target_021f0a4c),0);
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
  (*(u32 *)(gScreens+0x30)) = 7;
  (*(u32 *)(gScreens+0x158)) = 7;
  (*(u32 *)(gScreens+0x68)) = 1;
  (*(u32 *)(gScreens+0x6c)) = 1;
  (*(u32 *)(gScreens+0x190)) = 1;
  (*(u32 *)(gScreens+0x194)) = 1;
  (*(u32 *)(gScreens+0x24)) = 1;
  SetSceneLayerParams((void *)((u32)gMainBg1),3,0);
  (*(u32 *)(gScreens+0x14c)) = 1;
  SetSceneLayerParams((void *)((u32)gSubBg1),3,0);
  owner->field_44fe0 = 0;
  owner->field_44fed = 0;
  return;
}

