/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateResultsTransferRecordState ov024_021ec920_usa_recovered_operation
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define _s32_div_f target_020b3f68
#define SetTrackTempoAndPitch target_021e42ec
#define SetScenePanelVisibility target_021ef674
#define GetSceneActorPositionIndex target_021ef6ec
#define SetPanelSpriteYPositions target_021ef77c
#define SetFourSpriteAnimations target_021ef7e8
#define Thunk_DestructMicrogameScene_021efd44 target_021efd44
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define LoadCanvasCharFileWithFormat target_01ff8540
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define CheckFileExistsWhenIdle target_0200604c
#define LoadPaletteFromBuffer target_02007b0c
#define GetSpriteShapeSizeIndex target_02007eb0
#define FillTilemapRange target_02008e20
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define LoadScreenTilemap target_02009380
#define SetAnimationIfChanged target_0200aa6c
#define LoadSceneResourceMemory target_0200b1c0
#define LoadAndRegisterPaletteFile target_0200b288
#define RegisterPaletteFromData target_0200b2f4
#define LoadAndRegisterTextureFile target_0200b360
#define RegisterTextureFromData target_0200b3cc
#define GetMessageString target_0200c3cc
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define BuildTextGlyphs target_020123a0
#define SetSceneTrackPitch target_021e41c4
#define SelectPrimaryResource target_021ef100
#define SelectLowerBackgroundLayer target_021ef180
#define SetPrimarySceneVariant target_021ef200
#define UpdateLowerBackgroundLayer target_021ef2e0
#define SelectPrimaryEntry target_021ef3c0
#define SelectSecondaryEntry target_021ef448
#define LoadTileResourcePairMain target_021ef4d0
#define LoadTileResourcePairSub target_021ef564
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define SetSceneActorPairPosition target_021ef748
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021ef900;
extern M2C_UNK target_021ef908;
extern M2C_UNK target_021efd40;
extern M2C_UNK Thunk_DestructMicrogameScene_021efd44;
extern M2C_UNK target_021efd48;
extern M2C_UNK target_021efd4c;
extern M2C_UNK target_021efd50;
extern M2C_UNK target_021efe58;
extern M2C_UNK target_021efe5c;
extern M2C_UNK target_021efe60;
extern M2C_UNK target_021efe64;
extern M2C_UNK target_021efe68;
extern M2C_UNK target_021f04a8;
extern M2C_UNK target_021f04b0;
extern M2C_UNK target_021f04b8;
extern M2C_UNK target_021f04c4;
extern M2C_UNK target_021f04e0;
extern M2C_UNK target_021f0520;
extern M2C_UNK target_021f0540;
extern M2C_UNK target_021f0584;
extern M2C_UNK target_021f05d0;
extern M2C_UNK target_021f122c;
extern M2C_UNK target_021f12c8;
extern s32 InitCanvasSurface();
extern s32 FillBufferRange();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 CopyTilesWithDefault();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 ApplySpriteIfEnabled();
extern s32 PlaySoundEffect();
extern s32 PlaySoundEffectAlt();
extern s32 CheckFileExistsWhenIdle();
extern s32 LoadPaletteFromBuffer();
extern s32 GetSpriteShapeSizeIndex();
extern s32 FillTilemapRange();
extern s32 FillTileRect_02008ec0();
extern s32 CopyTilemapRectangle();
extern s32 LoadScreenTilemap();
extern s32 SetSpriteAnimationIndex();
extern s32 SetAnimationIfChanged();
extern s32 LoadSceneResourceMemory();
extern s32 LoadAndRegisterPaletteFile();
extern s32 RegisterPaletteFromData();
extern s32 LoadAndRegisterTextureFile();
extern s32 RegisterTextureFromData();
extern s32 GetMessageString();
extern s32 StartWidgetMotionDefault();
extern s32 StartWidgetMotion();
extern s32 PushAnimationKeyframe();
extern s32 UpdateAnimationTimer();
extern s32 SetControlVisibility();
extern s32 BuildTextGlyphs();
extern s32 _s32_div_f();
extern s32 target_020c0b70;
extern s32 target_021a2760;
extern s32 SetSceneTrackPitch();
extern s32 SetTrackTempoAndPitch();
extern s32 SelectPrimaryResource();
extern s32 SelectLowerBackgroundLayer();
extern s32 SetPrimarySceneVariant();
extern s32 UpdateLowerBackgroundLayer();
extern s32 SelectPrimaryEntry();
extern s32 SelectSecondaryEntry();
extern s32 LoadTileResourcePairMain();
extern s32 LoadTileResourcePairSub();
extern s32 UpdateSceneScrollOffset_021ef5f8();
extern s32 SetScenePanelVisibility();
extern s32 GetSceneActorPositionIndex();
extern s32 SetSceneActorPairPosition();
extern s32 SetPanelSpriteYPositions();
extern s32 SetFourSpriteAnimations();
extern s32 target_021f17a8;
extern s32 target_021f17b4;
extern s32 target_021f17c4;
extern s32 target_021f17d4;
extern s32 target_021f17e8;
extern s32 target_021f17f8;
extern u32 target_021f2df0;
extern u32 target_0221a378;
extern u32 target_0221a810;
extern u32 target_0221abb4;
extern u32 target_0221bd2c;
extern u32 target_0221fcd4;
extern u32 target_0222018c;

void UpdateResultsTransferRecordState(void *arg0) {
    s32 fixedValue;
    s32 temp_r2;
    s32 var_r8;

    SetSpriteAnimationIndex(arg0 + 0x43280, GetSceneActorPositionIndex((s32) arg0, M2C_FIELD(arg0, s32 *, 0x411F4), 0));
    M2C_FIELD(arg0, s32 *, 0x432B4) = _s32_div_f(target_020c0b70 << 0xC, 0x78);
    SetControlVisibility(arg0 + 0x431B8, 1);
    temp_r2 = M2C_FIELD(arg0, s32 *, 0x44748);
    M2C_FIELD(arg0, s32 *, 0x4474C) = temp_r2;
    M2C_FIELD(arg0, s32 *, 0x44750) = (s32) (temp_r2 + 0x154000);
    fixedValue = 0x280000;
    M2C_FIELD(arg0, s32 *, 0x44758) = fixedValue;
    SetPanelSpriteYPositions(arg0, (M2C_FIELD(arg0, s32 *, 0x44758) >> 0xC));
    SetFourSpriteAnimations(arg0, 0x10, 9);
    SetScenePanelVisibility(arg0, 1);
    var_r8 = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (arg0 + 0x438E8)), 1);
        var_r8 += 1;
    } while (var_r8 < 4);
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x190) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 1;
    PlaySoundEffect(arg0 + 0x462FC, 0x247);
    SetTrackTempoAndPitch(arg0, arg0 + 0x462FC);
}
