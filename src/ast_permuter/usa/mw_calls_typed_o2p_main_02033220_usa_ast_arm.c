/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneRecordWidget main_02033220_usa_ast
#define InitSoundHandle target_02005b54
#define ConstructPaletteResource target_02007930
#define ConstructArrayElements target_020b5f70
#define DestroySoundHandle target_02005b70
#define DestructWidgetParts_0203237c target_0203237c
#define ConstructMenuWidget target_02012a90
#define InitSceneSprite target_020322c4
#define InitWidgetArray target_0201683c
#define ConstructVirtualBaseWithVtt target_02002090
#define ConstructResource target_0200794c
#define ConstructWidget_0200dc94 target_0200dc94
#define ConstructWidget_0200dcd0 target_0200dcd0
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define FreeImageBufferB target_02012b0c
#define DestroyWidgetPanelMembers target_02043f0c
#define CopyRecord target_02034ca8
#define GetSpriteShapeSizeIndex target_02007eb0
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_02012898 target_02012898
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectAnimationByte16 target_02031458
#define IsMenuStateIdle target_02034e88
#define SetCircleWindow target_02037f5c
#define DynamicCast target_020b6384
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define GetEntryAt target_0201168c
#define ConstructWidgetList_02011758 target_02011758
#define InitMessageWindow target_020435b8
#define DestructTextLabel target_0204364c
#define ConstructPanel target_02043d54
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define LoadFile target_02001304
#define LoadTwoResources target_0200136c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define LoadPaletteData target_02007a08
#define LoadPaletteResourceAt target_02007a24
#define LoadSceneResourceDefault target_02007a58
#define LightenPaletteColors target_02007c60
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define InitPreviewDescriptor target_02016854
#define InitAudioStreamFields target_02016fac
#define ConstructStreamBaseVirtual target_02028464
#define ResetScriptSceneResources target_02034e08
#define JumpToScriptRecord target_02034f8c
#define DestroySceneWidgetResources target_02035ad4
#define DestroyTextControl target_02043798
#define ResetWidgetSubObjects target_02044530
#define DestroyArray target_020b6020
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
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
extern M2C_UNK ** ConstructVirtualBaseWithVtt();
extern M2C_UNK ** ConstructResource();
extern M2C_UNK ** ConstructWidget_0200dc94();
extern M2C_UNK ** ConstructWidget_0200dcd0();
extern M2C_UNK ** DestructWidgetList_02011b80();
extern M2C_UNK ** DestructWidgetList_02012908();
extern M2C_UNK ** FreeImageBufferB();
extern M2C_UNK ** DestroyWidgetPanelMembers();
extern s32 * CopyRecord();
extern s32 DestroySoundHandle();
extern s32 GetSpriteShapeSizeIndex();
extern s32 DestroyMemberAt20();
extern s32 DestructWidget_02012898();
extern s32 GetObjectAnimationByte15();
extern s32 GetObjectAnimationByte16();
extern s32 DestructWidgetParts_0203237c();
extern s32 IsMenuStateIdle();
extern s32 SetCircleWindow();
extern s32 DynamicCast();
extern u32 target_020b7d60;
extern u32 target_020b7d94;
extern u32 target_020c0544;
extern u32 target_020c0588;
extern u32 target_020c0e58;
extern u32 target_020c0ea0;
extern u32 target_020c0efc;
extern u32 target_020c0f50;
extern u32 target_020c0f5c;
extern u32 target_020c0f68;
extern u32 target_020c1424;
extern u32 target_020c1474;
extern u32 target_020c1628;
extern u32 target_020c1998;
extern u32 target_020c19f8;
extern u32 target_020c1a68;
extern u32 target_021a0a6c;
extern u32 target_021a0ae4;
extern void * DestructImageBuffer();
extern void * InitSoundHandle();
extern void * DestructImageBufferC();
extern void * ConstructMenuControlBase();
extern void * ConstructMenuControlBaseB();
extern void * GetEntryAt();
extern void * ConstructWidgetList_02011758();
extern void * ConstructMenuWidget();
extern void * InitSceneSprite();
extern void * InitMessageWindow();
extern void * DestructTextLabel();
extern void * ConstructPanel();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void ReleaseImageBuffer();
extern void LoadFile();
extern void LoadTwoResources();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
extern void ConstructPaletteResource();
extern void LoadPaletteData();
extern void LoadPaletteResourceAt();
extern void LoadSceneResourceDefault();
extern void LightenPaletteColors();
extern void ConstructSceneControlBase();
extern void ReleaseTileBuffer();
extern void SetSpriteAnimationIndex();
extern void SetControlVisibility();
extern void InitWidgetArray();
extern void InitPreviewDescriptor();
extern void InitAudioStreamFields();
extern void ConstructStreamBaseVirtual();
extern void ResetScriptSceneResources();
extern void JumpToScriptRecord();
extern void DestroySceneWidgetResources();
extern void DestroyTextControl();
extern void ResetWidgetSubObjects();
extern void ConstructArrayElements();
extern void DestroyArray();


undefined *ConstructSceneRecordWidget(undefined *arg0)
{
  *((undefined4 *) arg0) = (u32) (&target_020c0efc);
  *((undefined4 *) (arg0 + 4)) = 0;
  *((undefined4 *) arg0) = (u32) (&target_020c0ea0);
  ConstructArrayElements((int) (arg0 + 0x18), 0xf, 0x118, InitSceneSprite, (u32) DestructWidgetParts_0203237c);
  ConstructPaletteResource(arg0 + 0x1080);
  ConstructPaletteResource(arg0 + 0x108c);
  ConstructArrayElements((int) (arg0 + 0x1098), 4, 8, InitSoundHandle, (u32) DestroySoundHandle);
  InitSoundHandle(arg0 + 0x10b8);
  InitSoundHandle(arg0 + 0x10c0);
  InitSoundHandle(arg0 + 0x10c8);
  InitSoundHandle(arg0 + 0x10d0);
  ConstructMenuWidget(arg0 + 0x10ec);
  InitWidgetArray(arg0 + 0x116c);
  *((undefined4 *) (arg0 + 0xc)) = 0x18;
  *((undefined4 *) (arg0 + 0x10)) = 0;
  *((undefined4 *) (arg0 + 0x14)) = 0;
  *((undefined4 *) (arg0 + 0x10d8)) = 0;
  *((undefined4 *) (arg0 + 0x10dc)) = 0;
  *((undefined4 *) (arg0 + 0x10e0)) = 0;
  arg0[0x10e4] = 0;
  *((undefined4 *) (arg0 + 0x1178)) = 0;
  *((undefined4 *) (arg0 + 0x117c)) = 0;
  *((undefined2 *) (arg0 + 0x1180)) = 0xbc;
  *((undefined2 *) (arg0 + 0x1182)) = 0xbd;
  arg0[0x1184] = 1;
  return arg0;
}



