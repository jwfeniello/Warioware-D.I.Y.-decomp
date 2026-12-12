/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFadeAndSetCursor_021dffdc ov009_021dffdc_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndPlaySound target_02037bd4
#define CommitRecordSlotSave target_021e0f7c
#define DrawRecordListRow target_021e3cb0
#define LoadTwoResources target_0200136c
#define AdvanceSequenceCounter target_02001c50
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteOnce target_02005bbc
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define GetBitmapPixel target_0200962c
#define ResetBackgroundLayers target_02009b20
#define SetWidgetSpritePriority target_0200a90c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define InterpolateQuadratic target_0200c4e8
#define StartInterpolationReversed target_0200c558
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define _s32_div_f target_020b3f68
#define ReleaseSceneResourceSlots target_021df5ac
#define SizeMenuScrollBar target_021e0098
#define PositionMenuScrollBar target_021e01c4
#define UpdateMenuListScrollAnimation target_021e02ec
#define DrawMenuEntrySelection target_021e06fc
#define RefreshMenuListEntrySprites target_021e0bc0
#define DrawTaggedEntryLabel target_021e0dcc
#define AdvanceTileAnimationFrame target_021e1d2c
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a5855;
extern M2C_UNK target_021a58d5;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e0f60;
extern M2C_UNK CommitRecordSlotSave;
extern M2C_UNK target_021e1b80;
extern M2C_UNK target_021e3c6c;
extern M2C_UNK target_021e3c7c;
extern M2C_UNK target_021e3c8c;
extern M2C_UNK target_021e3c9c;
extern M2C_UNK DrawRecordListRow;
extern M2C_UNK target_021e3d4c;
extern M2C_UNK target_021e3d5c;
extern M2C_UNK target_021e3d6c;
extern M2C_UNK target_021e3d7c;
extern s32 LoadTwoResources();
extern s32 AdvanceSequenceCounter();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 GetTouchPosition();
extern s32 PlaySoundEffect();
extern s32 PlaySoundEffectAlt();
extern s32 ApplySpriteOnce();
extern s32 LoadSceneResourceDefault();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadBgPaletteSlot();
extern s32 LoadCharacterGraphicsFile();
extern s32 SetSceneLayerParams();
extern s32 FillTilemapRange();
extern s32 FillTileRect_02008ec0();
extern s32 CopyTilemapRectangle();
extern s32 LoadScreenTilemap();
extern s32 GetBitmapPixel();
extern s32 ResetBackgroundLayers();
extern s32 SetWidgetSpritePriority();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 LoadMessageBank();
extern s32 FreeResourceSlot();
extern s32 InterpolateQuadratic();
extern s32 StartInterpolationReversed();
extern s32 SetControlVisibility();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 ShowControlWithParams();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 ActivateButtonAndPlaySound();
extern s32 _s32_div_f();
extern s32 target_021a2760;
extern s32 ReleaseSceneResourceSlots();
extern s32 SizeMenuScrollBar();
extern s32 PositionMenuScrollBar();
extern s32 UpdateMenuListScrollAnimation();
extern s32 DrawMenuEntrySelection();
extern s32 RefreshMenuListEntrySprites();
extern s32 DrawTaggedEntryLabel();
extern s32 target_021e0f98;
extern s32 target_021e1018;
extern s32 target_021e10d8;
extern s32 AdvanceTileAnimationFrame;
extern s32 target_021e206c;
extern s32 target_021e236c;
extern s32 target_021e3cc4;
extern s32 target_021e3cd8;
extern s32 target_021e3cec;
extern s32 target_021e3cfc;
extern s32 target_021e3d10;
extern s32 target_021e3d28;
extern s32 target_021e3d3c;
extern u64 target_020b3f68_pair();

void StartFadeAndSetCursor_021dffdc(void *arg0, void *arg1) {
    s32 outgoing_0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x11168), 2, 0x10, 1, (s8) outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e1b80, s32 *, 0x98);
        point.y = VOL_FIELD(&target_021e1b80, s32 *, 0x9C) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1121C)) = point;
    }
}
