/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreationButtonPressHandler ov014_021e093c_usa_point_update
#define CopyRecordSlotData target_021e23e4
#define PlaySoundEffect target_02005ba4
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CheckFileExistsWhenIdle target_0200604c
#define GetSpriteTileNumber target_0200aa84
#define GetRecordSlotData target_02032274
#define IsSceneEnabled target_02039dbc
#define CheckScriptSceneReady target_02046d6c
#define IsRecordSlotUsed target_021e2330
#define IsRecordTabAvailable target_021e25fc
#define IsSceneModeFlagSet_021e2648 target_021e2648
#define GetMessageString target_0200c3cc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define SeekControlAnimationToEnd target_0200e360
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define SetCanvasPixel target_01ff89bc
#define DrawScaledTileMask target_01ff8f88
#define LoadTwoResources target_0200136c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define AllocateTileBuffer target_02008d08
#define FillTilemapRange target_02008e20
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadMessageBank target_0200c2e0
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveSpriteToObjectPos target_0200f144
#define StartSlideInFromLeft target_0200f3b4
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define SetWidgetHandler target_02011dbc
#define AttachSpriteWidgetWithCallbacks target_02011ddc
#define ShowControlWithParams target_02012198
#define InitializeScenePromptControls target_02035678
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define DrawEditorPromptBackground target_02038ca0
#define ResetGlobalMask1E8 target_02038dd0
#define InitSceneMessageWindow target_02038de4
#define InitSceneScriptControls target_02039d9c
#define InitializeNameKeyboardLayout target_0203ac8c
#define WriteEditedText_0203b55c target_0203b55c
#define HideControlAndRefresh target_02045e50
#define InitSceneScriptSpriteControl target_02046ca8
#define ReleaseSceneResources_021dfc24 target_021dfc24
#define RefreshSelectedTab target_021e18a8
#define SelectRecordTabItem target_021e1c78
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8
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
extern s32 LoadCanvasCharFileWithFormat();
extern s32 CheckFileExistsWhenIdle();
extern s32 GetSpriteTileNumber();
extern s32 GetRecordSlotData();
extern s32 IsSceneEnabled();
extern s32 CheckScriptSceneReady();
extern s32 IsRecordSlotUsed();
extern s32 CopyRecordSlotData();
extern s32 IsRecordTabAvailable();
extern s32 IsSceneModeFlagSet_021e2648();
extern s8 * GetMessageString();
extern u32 * LoadAndRegisterPaletteFile();
extern u32 * LoadAndRegisterTextureFile();
extern u32 SeekControlAnimationToEnd();
extern u8 target_020c94f4[];
extern u8 target_020ca010[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b34[];
extern u8 target_021a2760[];
extern u8 target_021a2c10[];
extern u8 target_021a2c18[];
extern u8 target_021a2c24[];
extern u8 target_021a2c28[];
extern u8 target_021b5d24[];
extern u8 target_021b5d40[];
extern u8 target_021cad24[];
extern u8 target_021cb850[];
extern u8 target_021e273c[];
extern u8 target_021e277c[];
extern u8 target_021e27bc[];
extern u8 target_021e283c[];
extern u8 target_021e2c00[];
extern u8 target_021e2c98[];
extern u8 target_021e2e9c[];
extern u8 target_021e2f1c[];
extern u8 target_021e2f9c[];
extern u8 target_021e30a4[];
extern u8 target_021e335c[];
extern u8 target_021e345c[];
extern u8 target_021e369c[];
extern u8 target_021e395c[];
extern u8 target_021e3968[];
extern u8 target_021e3974[];
extern u8 target_021e3980[];
extern u8 target_021e398c[];
extern u8 target_021e3998[];
extern u8 target_021e39a8[];
extern u8 target_021e39b4[];
extern u8 target_021e39c0[];
extern u8 target_021e39cc[];
extern u8 target_021e39e0[];
extern u8 target_021e39f4[];
extern void InitCanvasSurface();
extern void FillBufferRange();
extern void CopyTilesWithDefault();
extern void SetCanvasPixel();
extern void DrawScaledTileMask();
extern void LoadTwoResources();
extern void DestructSceneBase();
extern void ApplyDisplaySettings();
extern void PlaySoundEffect();
extern void StartScreenFadeOnce();
extern void ResetMenuSoundState();
extern void LoadBackgroundDefault();
extern void LoadBgPaletteSlot();
extern void LoadCharacterGraphicsFile();
extern void AllocateTileBuffer();
extern void FillTilemapRange();
extern void LoadScreenTilemap();
extern void ResetBackgroundLayers();
extern void ReloadBackgroundPalettes();
extern void SetSpriteAnimationIndex();
extern void LoadSceneCharResource();
extern void LoadMessageBank();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void SetAnimationCallback();
extern void MoveSpriteToObjectPos();
extern void RestartControlAnimation();
extern void StartSlideInFromLeft();
extern void AttachChildToVector_02010eb0();
extern void AttachSpriteWidgetToVector();
extern void SetSpriteAnimParams();
extern void SetEntryAnimation();
extern void SelectNodeEntry();
extern void SetWidgetHandler();
extern void AttachSpriteWidgetWithCallbacks();
extern void ShowControlWithParams();
extern void InitializeScenePromptControls();
extern void ActivateButtonAndPlaySound();
extern void ConfigurePromptActions_02038290();
extern void SizePromptToText();
extern void DrawEditorPromptBackground();
extern void ResetGlobalMask1E8();
extern void InitSceneMessageWindow();
extern void InitSceneScriptControls();
extern void InitializeNameKeyboardLayout();
extern void WriteEditedText_0203b55c();
extern void HideControlAndRefresh();
extern void InitSceneScriptSpriteControl();
extern void ReleaseSceneResources_021dfc24();
extern void RefreshSelectedTab();
extern void SelectRecordTabItem();
extern void DrawSceneEditTextLabels_021e1dd8();
extern void target_021e1f4c();

void CreationButtonPressHandler(undefined *arg0,int arg1)

{
  int iVar1;
  
  ActivateButtonAndPlaySound(arg0,(undefined *)arg1,'\0',1,0);
  CopyRecordSlotData(arg0,*(int *)(arg0 + 0x12964),(*(s32 *)target_021a2c28));
  target_021e1f4c(arg0);
  RestartControlAnimation(arg0 + 0x38,8);
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021e2c00+0x128));
      point.y = ((*(s32 *)(target_021e2c00+0x12c)) + -0x70);
      *(struct Point *)&(*(undefined4 *)(arg0 + 0xec)) = point;
  }
  arg0[0x58] = arg0[0x58] | 0x80;
  arg0[0xcb0] = arg0[0xcb0] & ~0x1u;
  PlaySoundEffect(arg0 + 0x120,0x23);
  return;
}
