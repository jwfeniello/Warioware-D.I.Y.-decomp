/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RecordButtonPressHandler ov008_021e19e8_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define ActivateButtonAndPlaySound target_02037bd4
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define LoadCanvasCharFileWithFormat target_01ff8540
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define CheckFileExistsWhenIdle target_0200604c
#define CallIfEnabled target_020075e0
#define LoadSceneResourceDefault target_02007a58
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadBackgroundDefault target_02007f08
#define LoadBgPaletteSlot target_020085c0
#define LoadCharacterGraphicsFile target_020088e0
#define ConstructSceneControlBase target_02008c18
#define DestructImageBufferC target_02008c44
#define AllocateTileBuffer target_02008d08
#define ReleaseTileBuffer target_02008dec
#define FillTilemapRange target_02008e20
#define CopyTilemap target_02008fe0
#define LoadScreenTilemap target_02009380
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadMessageBank target_0200c2e0
#define FreeResourceSlot target_0200c390
#define GetMessageString target_0200c3cc
#define StartAnimationSimple target_0200d730
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define PushControlAnimationKeyframe target_0200d840
#define EnableButtonAndRefresh target_0200e47c
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetControlVisibility target_0200ea20
#define SetControlPositionAndRefresh target_0200ef44
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define StartSlideInFromLeft target_0200f3b4
#define SetWidgetPositionX target_0200f5e0
#define SetWidgetPositionY target_0200f610
#define StartSlideInDiagonal target_0200f640
#define SetControlOffsetYAndRefresh target_0200f67c
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define SetRecordSlotHalfword target_0202a3dc
#define GetRecordSlotHalfword target_0202a3f0
#define CopyFromSaveSubBuffer target_0202b244
#define AllocAndLoadSceneBuffer target_0202b26c
#define FreeSaveDataBuffer target_0202b2c0
#define LoadSaveRecordToBuffer target_0202be60
#define CommitSaveWithWorkerSync target_0202c25c
#define GetSaveRecordSize target_0202d410
#define IsValidArchiveHeader target_0202da58
#define ClearAndInitRecord_0202e7c0 target_0202e7c0
#define InitMicrogameArchive target_0202e96c
#define ClearAndInitTrackData target_02031ebc
#define InitBlankRecordType1 target_02031f18
#define ClearBuffer3800_020320d0 target_020320d0
#define InitBlankRecordType2 target_020320e8
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define UpdatePaletteScrollAnimation target_020378f8
#define DrawEditorPromptBackground target_02038ca0
#define UpdateSceneLayerScroll target_02038cf0
#define UpdateScrollWithSpeedButton target_02038d04
#define InitSceneMessageWindow target_02038de4
#define IncrementCounter target_02039d4c
#define IsStorageFlag2Clear target_02039df4
#define InitializeNameKeyboardLayout target_0203ac8c
#define ReleaseWidgetBuffers target_0203b2e8
#define MemCopy32 target_020955c4
#define MemCopyAsm target_020956d8
#define ReleaseSceneResources_021dfc30 target_021dfc30
#define OpenCategorySelectionScreen target_021dfd6c
#define StartRecordPanelSlide target_021e2464
#define DrawRecordSlotTextAlt target_021e2b20
#define RenderRecordSlotPreviews target_021e2c6c
#define RefreshSelectedRecordPreview target_021e2d8c
#define UpdateRecordSlotActions target_021e2f18
#define FocusSelectedRecordSlot target_021e3118
#define DrawRecordSlotEntry target_021e3244
#define LoadRecordSlotArchives target_021e3578
#define OpenSceneModePrompt_021e63e0 target_021e63e0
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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021a2d24;
extern M2C_UNK target_021a2d4c;
extern M2C_UNK target_021a2d5f;
extern M2C_UNK target_021a33da;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021b5e14;
extern M2C_UNK target_021c3d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021cb854;
extern M2C_UNK target_021e5540;
extern M2C_UNK target_021e56d0;
extern M2C_UNK target_021e56dc;
extern M2C_UNK target_021e56f4;
extern M2C_UNK target_021e5700;
extern M2C_UNK target_021e5da6;
extern M2C_UNK target_021e5da8;
extern M2C_UNK target_021e63a4;
extern M2C_UNK target_021e63b0;
extern M2C_UNK target_021e63c0;
extern M2C_UNK target_021e63d0;
extern M2C_UNK target_021e6448;
extern M2C_UNK target_021e6458;
extern M2C_UNK target_021e6468;
extern M2C_UNK target_021e6474;
extern M2C_UNK target_021e64c4;
extern M2C_UNK target_021e64d4;
extern s16 target_020c0b5c;
extern s16 target_021a2b78;
extern s32 InitCanvasSurface();
extern s32 ReleaseImageBuffer();
extern s32 LoadCanvasCharFileWithFormat();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 ApplySpriteIfEnabled();
extern s32 PlaySoundEffect();
extern s32 PlaySoundEffectAlt();
extern s32 StartScreenFadeOnce();
extern s32 ResetMenuSoundState();
extern s32 CheckFileExistsWhenIdle();
extern s32 CallIfEnabled();
extern s32 LoadSceneResourceDefault();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadBackgroundDefault();
extern s32 LoadBgPaletteSlot();
extern s32 LoadCharacterGraphicsFile();
extern s32 ConstructSceneControlBase();
extern s32 DestructImageBufferC();
extern s32 AllocateTileBuffer();
extern s32 ReleaseTileBuffer();
extern s32 FillTilemapRange();
extern s32 CopyTilemap();
extern s32 LoadScreenTilemap();
extern s32 ResetBackgroundLayers();
extern s32 ReloadBackgroundPalettes();
extern s32 SetSpriteAnimationIndex();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 LoadMessageBank();
extern s32 FreeResourceSlot();
extern s32 GetMessageString();
extern s32 StartAnimationSimple();
extern s32 StartWidgetMotionDefault();
extern s32 UpdateAnimationTimer();
extern s32 PushControlAnimationKeyframe();
extern s32 EnableButtonAndRefresh();
extern s32 CloseControlIfOpen();
extern s32 SetWidgetPosition();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetControlPositionAndRefresh();
extern s32 MoveControlToControl();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 MoveSpriteToObjectPos();
extern s32 RestartControlAnimation();
extern s32 StartSlideInFromLeft();
extern s32 SetWidgetPositionX();
extern s32 SetWidgetPositionY();
extern s32 StartSlideInDiagonal();
extern s32 SetControlOffsetYAndRefresh();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetSpriteAnimParams();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 SetModeIfChanged();
extern s32 SetRecordSlotHalfword();
extern s32 GetRecordSlotHalfword();
extern s32 CopyFromSaveSubBuffer();
extern s32 AllocAndLoadSceneBuffer();
extern s32 FreeSaveDataBuffer();
extern s32 LoadSaveRecordToBuffer();
extern s32 CommitSaveWithWorkerSync();
extern s32 GetSaveRecordSize();
extern s32 IsValidArchiveHeader();
extern s32 ClearAndInitRecord_0202e7c0();
extern s32 InitMicrogameArchive();
extern s32 ClearAndInitTrackData();
extern s32 InitBlankRecordType1();
extern s32 ClearBuffer3800_020320d0();
extern s32 InitBlankRecordType2();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 UpdatePaletteScrollAnimation();
extern s32 ActivateButtonAndPlaySound();
extern s32 DrawEditorPromptBackground();
extern s32 UpdateSceneLayerScroll();
extern s32 UpdateScrollWithSpeedButton();
extern s32 InitSceneMessageWindow();
extern s32 IncrementCounter();
extern s32 IsStorageFlag2Clear();
extern s32 InitializeNameKeyboardLayout();
extern s32 ReleaseWidgetBuffers();
extern s32 MemCopy32();
extern s32 MemCopyAsm();
extern s32 target_021a0ad0;
extern s32 target_021a2760;
extern s32 target_021a2bb4;
extern s32 target_021a2bec;
extern s32 target_021a2bf0;
extern s32 target_021a2c24;
extern s32 target_021a2c34;
extern s32 target_021a5850;
extern s32 ReleaseSceneResources_021dfc30();
extern s32 OpenCategorySelectionScreen();
extern s32 StartRecordPanelSlide();
extern s32 DrawRecordSlotTextAlt();
extern s32 RenderRecordSlotPreviews();
extern s32 RefreshSelectedRecordPreview();
extern s32 UpdateRecordSlotActions();
extern s32 FocusSelectedRecordSlot();
extern s32 DrawRecordSlotEntry();
extern s32 LoadRecordSlotArchives();
extern s32 target_021e37c8;
extern s32 target_021e39c8;
extern s32 target_021e3e48;
extern s32 target_021e46c8;
extern s32 target_021e5b64;
extern s32 target_021e5c64;
extern s32 target_021e5da4;
extern s32 target_021e6064;
extern s32 OpenSceneModePrompt_021e63e0;
extern s32 target_021e63f0;
extern s32 target_021e6400;
extern s32 target_021e6410;
extern s32 target_021e6420;
extern s32 target_021e6434;
extern s32 target_021e6488;
extern s32 target_021e649c;
extern s32 target_021e64b0;
extern s32 target_021e6514;
extern void *target_021cb850;

void RecordButtonPressHandler(void *arg0, void *arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, arg1, 0U, 1, outgoing_0);
    target_021a2bec = VOL_FIELD(arg0, s32 *, 0x2FB24);
    SetAnimationActive(arg0 + 0x2492C, 0);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg0 + 0x38, 9U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e5540, s32 *, 0xF0);
        point.y = VOL_FIELD(&target_021e5540, s32 *, 0xF4) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
