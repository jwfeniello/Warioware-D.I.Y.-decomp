/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearSceneFlagAndSetPos ov012_021e6190_usa_point_update
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define FillTilemapRange target_02008e20
#define CopyTilemap target_02008fe0
#define LoadScreenTilemap target_02009380
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define CopyMicrogameScriptData target_0202efe4
#define ClearGameObject target_02030328
#define DrawSpriteText_020376c4 target_020376c4
#define DrawNumber target_02037970
#define DrawNumberAlt target_02037ad4
#define ActivateButtonAndPlaySound target_02037bd4
#define ConfigurePromptActions_02038290 target_02038290
#define SizePromptToText target_020388fc
#define DrawEditorPromptBackground target_02038ca0
#define DrawRemappedSpriteText target_02039bd8
#define InitializeNameKeyboardLayout target_0203ac8c
#define ResetTextEditorState target_0203b330
#define OpenTextInputEditor target_0203b350
#define WriteEditedText_0203b3d0 target_0203b3d0
#define OpenTextEditorField target_0203cd4c
#define LoadObjectPreviewFrames target_021e7208
#define DrawEditorTextFieldSprites target_021e74ec
#define RenderObjectThumbnail target_021e75e4
#define DrawCreationModeBackgrounds target_021e787c
#define LoadEditorTextFieldTilemap target_021e7ae0
#define RefreshCreationModeStatusDisplay target_021e7c8c
#define RefreshObjectSlotButtons target_021e8460
#define SetCreationCapacitySprite target_021e87d4
#define UpdateObjectCapacityIndicator target_021e9488
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
#define ClearObjectNameEntry target_02030f94
#define ClearTextFieldTerminator target_020315e4
#define PickRandomMessageFromBank29 target_0203a4c8
#define GetSpriteTileNumber target_0200aa84
#define GetMessageString target_0200c3cc
#define GetObjectNameString target_02031018
#define GetObjectTotalCapacity target_02031188
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte16 target_02031458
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 ConstructImageBuffer();
 DestructImageBuffer();
 InitCanvasSurface();
 FillBufferRange();
 DrawGlyphWithDefault();
 CopyTilesWithDefault();
 LoadTwoResources();
 PlaySoundEffect();
 ResetMenuSoundState();
 FillTilemapRange();
 CopyTilemap();
 LoadScreenTilemap();
 CloseControlIfOpen();
 SetControlVisibility();
 SetAnimationActive();
 SetAnimationCallback();
 MoveControlToControl();
 MoveWidgetToAbsolutePositionAlt();
 MoveSpriteToObjectPos();
 RestartControlAnimation();
 SetEntryAnimation();
 ShowControlWithParams();
 SetModeIfChanged();
 CopyMicrogameScriptData();
 target_0202f1a8();
 ClearGameObject();
 DrawSpriteText_020376c4();
 DrawNumber();
 DrawNumberAlt();
 ActivateButtonAndPlaySound();
 ConfigurePromptActions_02038290();
 SizePromptToText();
 DrawEditorPromptBackground();
 DrawRemappedSpriteText();
 InitializeNameKeyboardLayout();
 ResetTextEditorState();
 OpenTextInputEditor();
 WriteEditedText_0203b3d0();
 OpenTextEditorField();
 LoadObjectPreviewFrames();
 target_021e7318();
 DrawEditorTextFieldSprites();
 RenderObjectThumbnail();
 DrawCreationModeBackgrounds();
 LoadEditorTextFieldTilemap();
 RefreshCreationModeStatusDisplay();
 RefreshObjectSlotButtons();
 SetCreationCapacitySprite();
 target_021e896c();
 UpdateObjectCapacityIndicator();
 UpdateObjectCapacityAnimation();
 UpdateSlotCountDigits();
M2C_UNK * ClearObjectNameEntry();
M2C_UNK * ClearTextFieldTerminator();
extern M2C_UNK *target_021cb850;
extern M2C_UNK PickRandomMessageFromBank29;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ef1d0;
extern M2C_UNK target_021ef33c;
extern M2C_UNK target_021ef34c;
extern s32 target_021a2c24;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern u8 target_021a2b66;
s32 GetSpriteTileNumber();
s32 GetMessageString();
s32 GetObjectNameString();
s32 GetObjectTotalCapacity();
s32 GetObjectAnimationCapacity();
s32 GetFreeObjectTileCount();
s32 GetObjectAnimationByte16();

void ClearSceneFlagAndSetPos(void *arg0) {
    s32 sp4;
    s32 sp0;
    s32 temp_r2;

    VOL_FIELD(arg0, s8 *, 0x1E818) = 0;
    VOL_FIELD(arg0, s32 *, 0x44D0) = 0;
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0xF8);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0xFC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4520)) = point;
    }
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
}
