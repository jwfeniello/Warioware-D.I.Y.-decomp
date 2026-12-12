/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceDefault target_02007a58
#define SetSceneLayerParams target_02008ddc
#define LoadSceneResourceFile target_0200b0d8
#define LoadTwoResources target_0200136c
#define ApplySpriteIfEnabled target_02005b84
#define FillTilemapRange target_02008e20
#define LoadMessageBank target_0200c2e0
#define DestructControlWithVirtualCleanup target_02012838
#define Thunk_DestructMicrogameScene_021efd44 target_021efd44
#define DecodeClampedDate target_021eff84
#define DragEditorTimelineCursor target_021f00d0
#define GetSceneActorPositionIndex target_021ef6ec
#define LoadCanvasCharFileWithFormat target_01ff8540
#define DestroySoundHandle target_02005b70
#define CheckFileExistsWhenIdle target_0200604c
#define LinearInterpolate target_0200c4b8
#define InterpolateQuadratic target_0200c4e8
#define DestructWidget_02012898 target_02012898
#define _s32_div_f target_020b3f68
#define GetMessageString target_0200c3cc
#define LoadAndRegisterPaletteFile target_0200b288
#define RegisterPaletteFromData target_0200b2f4
#define LoadAndRegisterTextureFile target_0200b360
#define RegisterTextureFromData target_0200b3cc
#define GetInputStateByte810 target_020059d8
#define DestructImageBuffer target_01ff81fc
#define DestructImageBufferC target_02008c44
#define DestructMicrogameRuntimeSceneBase target_021deef0
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define FreeHeapLocked target_0200274c
#define OperatorDelete_02002878 target_02002878
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define LoadSceneBackgroundCharData target_02008a28
#define ReleaseTileBuffer target_02008dec
#define FillTileRect_02008ec0 target_02008ec0
#define LoadTileResourceAt target_02008fac
#define CopyTilemapRectangle target_0200906c
#define SetAnimationIfChanged target_0200aa6c
#define LoadSceneResourceMemory target_0200b1c0
#define FreeResourceSlot target_0200c390
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define PushAnimationKeyframe target_0200d7bc
#define UpdateAnimationTimer target_0200d814
#define BuildTextGlyphs target_020123a0
#define DestroyArray target_020b6020
#define SetSceneTrackPitch target_021e41c4
#define SetTrackTempoAndPitch target_021e42ec
#define ReleaseScenePanelResources target_021eed68
#define UpdateResultsSpriteAnimation target_021eef68
#define SelectPrimaryResource target_021ef100
#define SelectLowerBackgroundLayer target_021ef180
#define SetPrimarySceneVariant target_021ef200
#define UpdateLowerBackgroundLayer target_021ef2e0
#define SelectPrimaryEntry target_021ef3c0
#define SelectSecondaryEntry target_021ef448
#define LoadTileResourcePairMain target_021ef4d0
#define LoadTileResourcePairSub target_021ef564
#define UpdateSceneScrollOffset_021ef5f8 target_021ef5f8
#define SetScenePanelVisibility target_021ef674
#define SetSceneActorPairPosition target_021ef748
#define SetPanelSpriteYPositions target_021ef77c
#define SetFourSpriteAnimations target_021ef7e8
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
M2C_UNK ** DestructControlWithVirtualCleanup(M2C_UNK **);
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c97d8;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021ef900;
extern M2C_UNK target_021ef908;
extern M2C_UNK target_021ef958;
extern M2C_UNK target_021ef95c;
extern M2C_UNK target_021ef960;
extern M2C_UNK target_021ef964;
extern M2C_UNK target_021ef968;
extern M2C_UNK target_021efa44;
extern M2C_UNK target_021efb10;
extern M2C_UNK target_021efb14;
extern M2C_UNK target_021efb18;
extern M2C_UNK target_021efb1c;
extern M2C_UNK target_021efb20;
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
extern M2C_UNK DecodeClampedDate;
extern M2C_UNK target_021eff88;
extern M2C_UNK target_021eff8c;
extern M2C_UNK target_021eff90;
extern M2C_UNK target_021eff94;
extern M2C_UNK target_021f00c4;
extern M2C_UNK target_021f00c8;
extern M2C_UNK target_021f00cc;
extern M2C_UNK DragEditorTimelineCursor;
extern M2C_UNK target_021f00d4;
extern M2C_UNK target_021f04a8;
extern M2C_UNK target_021f04b0;
extern M2C_UNK target_021f04b8;
extern M2C_UNK target_021f04c4;
extern M2C_UNK target_021f04e0;
extern M2C_UNK target_021f0500;
extern M2C_UNK target_021f0520;
extern M2C_UNK target_021f0540;
extern M2C_UNK target_021f0560;
extern M2C_UNK target_021f0584;
extern M2C_UNK target_021f05d0;
extern M2C_UNK target_021f111c;
extern M2C_UNK target_021f122c;
extern M2C_UNK target_021f12c8;
extern M2C_UNK target_021f149c;
extern M2C_UNK target_021f14fc;
extern M2C_UNK target_021f15fc;
extern M2C_UNK target_021f185c;
extern M2C_UNK target_021f18a0;
extern M2C_UNK target_0221c9f0;
extern s32 target_020c0b70;
extern s32 target_021a2760;
extern s32 target_021f05ac;
extern s32 target_021f17a8;
extern s32 target_021f17b4;
extern s32 target_021f17c4;
extern s32 target_021f17d4;
extern s32 target_021f17e8;
extern s32 target_021f17f8;
extern s32 target_021f1808;
extern s32 target_021f1818;
extern s32 target_021f1828;
extern s32 target_021f1838;
extern s32 target_021f184c;
extern s32 target_021f186c;
extern s32 target_021f1880;
extern s32 target_021f1890;
extern u32 target_021f2df0;
extern u32 target_021fef20;
extern u32 target_0221a378;
extern u32 target_0221a810;
extern u32 target_0221abb4;
extern u32 target_0221bd2c;
extern u32 target_0221cb38;
extern u32 target_0221cf0c;
extern u32 target_0221d488;
extern u32 target_0221fcd4;
extern u32 target_0222018c;
s16 GetSceneActorPositionIndex(s32, s32);
s32 LoadCanvasCharFileWithFormat(void *, M2C_UNK *, s32, s32);
s32 DestroySoundHandle(void *);
s32 CheckFileExistsWhenIdle(void *, s32);
s32 GetSpriteShapeSizeIndex(s32);
s32 LinearInterpolate(s32, s32, s32, s32, s32);
s32 InterpolateQuadratic(s32, s32, s32, s32, s32);
s32 DestructWidget_02012898(void *);
s32 _s32_div_f(s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 * LoadAndRegisterPaletteFile(void *, M2C_UNK *, s32);
u32 * RegisterPaletteFromData(void *, u32 *, s32);
u32 * LoadAndRegisterTextureFile(void *, M2C_UNK *, s32);
u32 * RegisterTextureFromData(void *, u32 *, s32);
u32 LoadPaletteFromBuffer(void *, void *, s32);
u8 GetInputStateByte810(void *);
void * DestructImageBuffer(void *);
void * DestructImageBufferC(void *);
void * DestructMicrogameRuntimeSceneBase(void *, void *);
void InitCanvasSurface(void *, s32, u32);
void ReleaseImageBuffer(void *);
void FillBufferRange(void *, s32);
void CopyTilesWithDefault(void *, s32, s32);
void LoadTwoResources(M2C_UNK *);
void FreeHeapLocked(void);
void OperatorDelete_02002878(void *);
void ApplySpriteIfEnabled(void *, s32);
void PlaySoundEffect(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void LoadSceneResourceDefault(s32, M2C_UNK *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void LoadSceneBackgroundCharData(s32, u32 *, s32, s32);
void SetSceneLayerParams(void *, s16, s32);
void ReleaseTileBuffer(void *);
void FillTilemapRange(void *, u16);
void FillTileRect_02008ec0(void *, s32, s32, u32, u32, s32);
void LoadTileResourceAt(void *, s32, void *);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetAnimationIfChanged(void *, s32);
void LoadSceneResourceFile(void *, s32, s32, s32, u8);
void LoadSceneResourceMemory(void *, s32, u32 *, s32, u8);
void LoadMessageBank(M2C_UNK *, s32);
void FreeResourceSlot(M2C_UNK *, s32);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void StartWidgetMotion(s16, u8, u8, s32, s32, s32, s32);
void PushAnimationKeyframe(void *, u16, s16, s16, s16, u8, u8, s16);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void AttachChildToVector_02010eb0(void *, void *);
void SetSpriteAnimParams(void *, s32, s32, s32);
void BuildTextGlyphs(void **, s32, s32, s16, s32, s32, s32, s32, s32, s8 *, s32, void *, s32, s32, s32);
void DestroyArray(void *, s32, s32, void *);
void SetSceneTrackPitch(void *);
void SetTrackTempoAndPitch(void *, void *);
void ReleaseScenePanelResources(void *);
void UpdateResultsSpriteAnimation(void *, s32);
void SelectPrimaryResource(void *, s32);
void SelectLowerBackgroundLayer(void *, s32);
void SetPrimarySceneVariant(void *, s32);
void UpdateLowerBackgroundLayer(void *, s32);
void SelectPrimaryEntry(void *, s32);
void SelectSecondaryEntry(void *, s32);
void LoadTileResourcePairMain(void *, s32);
void LoadTileResourcePairSub(void *, s32);
void UpdateSceneScrollOffset_021ef5f8(void *, s32);
void SetScenePanelVisibility(void *, s32);
void SetSceneActorPairPosition(void *, s16);
void SetPanelSpriteYPositions(void *, s16);
void SetFourSpriteAnimations(void *, s32, s32);

void ov024_021e9340_usa_optimizer_match(void *arg0) {
    s32 temp_r8;
    s32 temp_r9;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r8;
    void *temp_r11;
    void *temp_r1;
    void *temp_r2;
    void *temp_r9_2;

    LoadTwoResources(&target_021f17a8);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x17;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x17;
    M2C_FIELD(&target_020c94f4, s32 *, 0x34) = 2;
    SetSceneLayerParams(&target_021a0af8, 2, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x15C) = 2;
    SetSceneLayerParams(&target_021a0b48, 2, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x30) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x158) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x48) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x170) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x190) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 2;
    LoadPaletteFromBuffer((void *) ((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) &target_021a0a6c), &target_021f18a0, 0);
    LoadPaletteFromBuffer((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), &target_021f18a0, 0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x18)) + (s32) &target_021a0a6c, &target_021f1808, 0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x28)) + (s32) &target_021a0a6c, &target_021f1808, 0);
    LoadCharacterGraphicsFile(0x15, &target_021f1818, 0, 0);
    LoadCharacterGraphicsFile(0x16, &target_021f1828, 0, 0);
    LoadCharacterGraphicsFile(0x25, &target_021f1838, 0, 0);
    LoadCharacterGraphicsFile(0x26, &target_021f184c, 0, 0);
    LoadSceneResourceFile(&target_021a0b70, 0x10, (s32) &target_021f185c, 0, 0U);
    LoadSceneResourceFile(&target_021a0b70, 0x20, (s32) &target_021f185c, 0, 0U);
    LoadScreenTilemap(&target_021a0ae4, &target_021f186c, 0, 0);
    LoadScreenTilemap(&target_021a0af8, &target_021f1880, 0, 0);
    FillTilemapRange(&target_021a0b34, 0U);
    LoadScreenTilemap(&target_021a0b48, &target_021f1890, 0, 0);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x38) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x88) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x9C) = 1;
    SetSpriteAnimParams(arg0 + 0x44998, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44B04) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x44A60, 1);
    M2C_FIELD(arg0, s16 *, 0x449AC) = 0x2A;
    M2C_FIELD(arg0, s16 *, 0x449AE) = 0x16;
    SetControlVisibility(arg0 + 0x44998, 0);
    SetSpriteAnimParams(arg0 + 0x44B08, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44C74) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x44BD0, 5);
    M2C_FIELD(arg0, s16 *, 0x44B1C) = 0x9A;
    M2C_FIELD(arg0, s16 *, 0x44B1E) = 0x41;
    SetSpriteAnimParams(arg0 + 0x44C78, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44DE4) = 0x18;
    SetSpriteAnimationIndex(arg0 + 0x44D40, 0xD);
    SetControlVisibility(arg0 + 0x44C78, 0);
    SetSpriteAnimParams(arg0 + 0x44DE8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44F54) = 0x18;
    SetSpriteAnimationIndex(arg0 + 0x44EB0, 0xC);
    SetControlVisibility(arg0 + 0x44DE8, 0);
    var_r8 = 0;
    do {
        temp_r9 = var_r8 * 0x170;
        temp_r11 = arg0 + 0x44F58 + temp_r9;
        SetSpriteAnimParams(temp_r11, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
        SetSpriteAnimationIndex(temp_r11 + 0xC8, 0x11);
        var_r8 += 1;
        temp_r1 = arg0 + temp_r9;
        M2C_FIELD(temp_r1, s16 *, 0x44F6C) = 0x4B;
        M2C_FIELD(temp_r1, s16 *, 0x44F6E) = 0x50;
    } while (var_r8 < 2);
    M2C_FIELD(arg0, s16 *, 0x450C4) = 0x18;
    M2C_FIELD(arg0, s16 *, 0x45234) = 0x28;
    SetControlVisibility(arg0 + 0x450C8, 0);
    SetSpriteAnimParams(arg0 + 0x45238, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x453A4) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x45300, 9);
    SetControlVisibility(arg0 + 0x45238, 0);
    SetSpriteAnimParams(arg0 + 0x453A8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x45514) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x45470, 0);
    SetControlVisibility(arg0 + 0x453A8, 0);
    M2C_FIELD(arg0, s16 *, 0x453BC) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x453BE) = 0x94;
    var_r7 = 0;
    do {
        temp_r8 = var_r7 * 0x170;
        temp_r9_2 = arg0 + 0x45518 + temp_r8;
        SetSpriteAnimParams(temp_r9_2, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
        SetSpriteAnimationIndex(temp_r9_2 + 0xC8, 0x15);
        SetControlVisibility(temp_r9_2, 0);
        temp_r2 = arg0 + temp_r8;
        var_r7 += 1;
        M2C_FIELD(temp_r2, s16 *, 0x4552C) = 0x4B;
        M2C_FIELD(temp_r2, s16 *, 0x4552E) = 0x94;
    } while (var_r7 < 2);
    M2C_FIELD(arg0, s16 *, 0x45684) = 0x18;
    M2C_FIELD(arg0, s16 *, 0x457F4) = 0x28;
    SetSpriteAnimParams(arg0 + 0x457F8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x45964) = 0x18;
    SetControlVisibility(arg0 + 0x457F8, 0);
    SetSpriteAnimParams(arg0 + 0x45968, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    SetSpriteAnimationIndex(arg0 + 0x45A30, 0);
    M2C_FIELD(arg0, s16 *, 0x45AD4) = 0x18;
    SetControlVisibility(arg0 + 0x45968, 0);
    M2C_FIELD(arg0, s16 *, 0x4597C) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x4597E) = 0x28;
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44998);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44B08);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44C78);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44DE8);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x457F8);
    var_r7_2 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0x2704, (void *) ((var_r7_2 * 0x170) + (s32) (arg0 + 0x44F58)));
        var_r7_2 += 1;
    } while (var_r7_2 < 2);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45238);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x453A8);
    var_r7_3 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0x2704, (void *) ((var_r7_3 * 0x170) + (s32) (arg0 + 0x45518)));
        var_r7_3 += 1;
    } while (var_r7_3 < 2);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45968);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45AD8);
    LoadMessageBank(&target_021a2760, 0x38);
    M2C_FIELD(arg0, s16 *, 0x45AEC) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x45AEE) = 0x96;
    M2C_FIELD(arg0, s32 *, 0x44748) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BB4) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BB8) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BBC) = 0xC0000;
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1F9);
    M2C_FIELD(arg0, s8 *, 0x46304) = 0;
    M2C_FIELD(arg0, s8 *, 0x46305) = 0;
    M2C_FIELD(arg0, s8 *, 0x46306) = 0;
}
