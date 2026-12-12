/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountSceneChildAnimationFrames main_020345d4_usa_recovered_types
#define IsObjectSlotUsed target_02030964
#define GetObjectAnimationByte target_02030fec
#define ConstructVirtualBaseWithVtt target_02002090
#define ConstructResource target_0200794c
#define ConstructWidget_0200dcd0 target_0200dcd0
#define DestructWidgetList_02011b80 target_02011b80
#define DestructWidgetList_02012908 target_02012908
#define FreeImageBufferB target_02012b0c
#define DestroyWidgetPanelMembers target_02043f0c
#define CopyRecord target_02034ca8
#define NextMicrogameRandomValue target_01ff8024
#define DestroySoundHandle target_02005b70
#define GetSpriteShapeSizeIndex target_02007eb0
#define DestroyMemberAt20 target_0200cd04
#define DestructWidget_02012898 target_02012898
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectFrameTile target_020310dc
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define DestructWidgetParts_0203237c target_0203237c
#define IsMenuStateIdle target_02034e88
#define SetCircleWindow target_02037f5c
#define DynamicCast target_020b6384
#define GetObjectFrameTileCount target_0203127c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define DestructImageBuffer target_01ff81fc
#define InitSoundHandle target_02005b54
#define DestructImageBufferC target_02008c44
#define ConstructMenuControlBase target_0200fe84
#define ConstructMenuControlBaseB target_0200feb4
#define GetEntryAt target_0201168c
#define ConstructWidgetList_02011758 target_02011758
#define ConstructMenuWidget target_02012a90
#define InitSceneSprite target_020322c4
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
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define PlaySoundEffect target_02005ba4
#define ConstructPaletteResource target_02007930
#define LoadPaletteData target_02007a08
#define LoadPaletteResourceAt target_02007a24
#define LoadSceneResourceDefault target_02007a58
#define LightenPaletteColors target_02007c60
#define ConstructSceneControlBase target_02008c18
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define DrawTiledWindow target_0200910c
#define LoadScreenTilemap target_02009380
#define UpdateSpriteIfActive target_02009ecc
#define LoadSceneCharResource target_0200aff0
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlPositionNegY target_0200f350
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetWidgetListVisibility target_020116a4
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define InitWidgetArray target_0201683c
#define InitPreviewDescriptor target_02016854
#define InitAudioStreamFields target_02016fac
#define ConstructStreamBaseVirtual target_02028464
#define SetSceneChildVisibility target_0203378c
#define UpdateScenePalettes target_02034480
#define SelectScriptAndLoadRecord target_02034c58
#define ClampInt_02034dec target_02034dec
#define ResetScriptSceneResources target_02034e08
#define JumpToScriptRecord target_02034f8c
#define DestroySceneWidgetResources target_02035ad4
#define DestroyTextControl target_02043798
#define ResetWidgetSubObjects target_02044530
#define NNS_G2dMapScrToCharText target_0208b14c
#define GX_BeginLoadBGExtPltt target_02091f04
#define GX_LoadBGExtPltt target_02091fa4
#define GX_EndLoadBGExtPltt target_02092014
#define StoreGlobalValue target_02092154
#define GXS_LoadBGExtPltt target_0209216c
#define GXS_EndLoadBGExtPltt target_020921d0
#define StoreGlobalValue18 target_02092210
#define GXS_LoadOBJExtPltt target_02092228
#define GXS_EndLoadOBJExtPltt target_0209228c
#define DC_FlushRange target_02093e28
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define ConstructArrayElements target_020b5f70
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
typedef unsigned char uchar;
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
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern M2C_UNK ** ConstructVirtualBaseWithVtt();
extern M2C_UNK ** ConstructResource();
extern M2C_UNK ** ConstructWidget_0200dcd0();
extern M2C_UNK ** DestructWidgetList_02011b80();
extern M2C_UNK ** DestructWidgetList_02012908();
extern M2C_UNK ** FreeImageBufferB();
extern M2C_UNK ** DestroyWidgetPanelMembers();
extern s32 * CopyRecord();
extern s32 NextMicrogameRandomValue();
extern s32 DestroySoundHandle();
extern s32 GetSpriteShapeSizeIndex();
extern s32 DestroyMemberAt20();
extern s32 DestructWidget_02012898();
extern s32 IsObjectSlotUsed();
extern s32 GetObjectAnimationByte15();
extern s32 GetObjectFrameTile();
extern s32 GetObjectAnimationByte16();
extern s32 GetObjectFrameTiles_02031498();
extern s32 DestructWidgetParts_0203237c();
extern s32 target_020345d4();
extern s32 IsMenuStateIdle();
extern s32 SetCircleWindow();
extern s32 DynamicCast();
extern u16 GetObjectFrameTileCount();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u8 target_01ffe200[];
extern u8 GetObjectAnimationByte();
extern u8 target_020b7d60[];
extern u8 target_020b7d94[];
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c0ea0[];
extern u8 target_020c0efc[];
extern u8 target_020c0f50[];
extern u8 target_020c0f5c[];
extern u8 target_020c0f68[];
extern u8 target_020c1424[];
extern u8 target_020c1474[];
extern u8 target_020c1478[];
extern u8 target_020c1628[];
extern u8 target_020c167c[];
extern u8 target_020c16bc[];
extern u8 target_020c16fc[];
extern u8 target_020c173c[];
extern u8 target_020c177c[];
extern u8 target_020c17bc[];
extern u8 target_020c17fc[];
extern u8 target_020c1998[];
extern u8 target_020c19f8[];
extern u8 target_020c1a68[];
extern u8 target_020c1a88[];
extern u8 target_020c1a94[];
extern u8 target_020c1aa4[];
extern u8 target_020c1ab4[];
extern u8 target_020c1ac0[];
extern u8 target_020c1acc[];
extern u8 target_020c1ad8[];
extern u8 target_020c94f4[];
extern u8 target_021a0a6c[];
extern u8 target_021a0a9c[];
extern u8 target_021a0aa8[];
extern u8 target_021a0ab4[];
extern u8 target_021a0ae4[];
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
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void ConstructPaletteResource();
extern void LoadPaletteData();
extern void LoadPaletteResourceAt();
extern void LoadSceneResourceDefault();
extern void LightenPaletteColors();
extern void ConstructSceneControlBase();
extern void ReleaseTileBuffer();
extern void FillTilemapRange();
extern void DrawTiledWindow();
extern void LoadScreenTilemap();
extern void UpdateSpriteIfActive();
extern void LoadSceneCharResource();
extern void ClearFlagAndRefresh_0200d49c();
extern void StartWidgetMotion();
extern void UpdateAnimationTimer();
extern void SetControlVisibility();
extern void SetControlPositionAndRefresh();
extern void SetControlPositionNegY();
extern void AttachChildToVector_02010eb0();
extern void SetWidgetListVisibility();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void InitWidgetArray();
extern void InitPreviewDescriptor();
extern void InitAudioStreamFields();
extern void ConstructStreamBaseVirtual();
extern void SetSceneChildVisibility();
extern void UpdateScenePalettes();
extern void SelectScriptAndLoadRecord();
extern void ClampInt_02034dec();
extern void ResetScriptSceneResources();
extern void JumpToScriptRecord();
extern void DestroySceneWidgetResources();
extern void DestroyTextControl();
extern void ResetWidgetSubObjects();
extern void NNS_G2dMapScrToCharText();
extern void GX_BeginLoadBGExtPltt();
extern void GX_LoadBGExtPltt();
extern void GX_EndLoadBGExtPltt();
extern void StoreGlobalValue();
extern void GXS_LoadBGExtPltt();
extern void GXS_EndLoadBGExtPltt();
extern void StoreGlobalValue18();
extern void GXS_LoadOBJExtPltt();
extern void GXS_EndLoadOBJExtPltt();
extern void DC_FlushRange();
extern void MemFill32();
extern void MemCopy32();
extern void ConstructArrayElements();
extern void DestroyArray();

int CountSceneChildAnimationFrames(undefined *arg0)

{
  uchar uVar1;
  int iVar2;
  int iVar3;
  int arg1;
  
  if (*(int *)(arg0 + 4) == 0) {
    return 0;
  }
  iVar3 = 0;
  arg1 = 0;
  do {
    iVar2 = IsObjectSlotUsed(*(int *)(arg0 + 4),arg1);
    if (iVar2 != 0) {
      uVar1 = GetObjectAnimationByte(*(int *)(arg0 + 4),arg1);
      if (uVar1 == '\x02') {
        iVar3 = iVar3 + 4;
      } else {
        iVar3 = iVar3 + 1;
      }
      iVar3 = iVar3 + *(int *)(arg0 + 0x117c);
    }
    arg1 = arg1 + 1;
  } while (arg1 < 0xf);
  return iVar3;
}
