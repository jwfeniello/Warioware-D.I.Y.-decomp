/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSceneFadeAndSetPos ov028_021df420_usa_point_update
#define ShowControlWithParams target_02012198
#define ActivateButtonAndResetCursorH target_021dfed0
#define ResetObjectAndPlaySound_B target_021dfee8
#define SelectEntryAndPlaySound target_021dff60
#define AnimateSoundSlotSelection target_021dff6c
#define NextMicrogameRandomValue target_01ff8024
#define InitCanvasSurface target_01ff82f0
#define ReleaseImageBuffer target_01ff8364
#define FillBufferRange target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define LoadFile target_02001304
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define ApplySpriteIfEnabled target_02005b84
#define CheckFileExistsWhenIdle target_0200604c
#define FreeDynamicBuffer target_020079c0
#define LoadPaletteData target_02007a08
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
#define LoadTileResourceAt target_02008fac
#define DrawTiledWindow target_0200910c
#define LoadScreenTilemap target_02009380
#define FillTileGrid target_020095d4
#define ResetBackgroundLayers target_02009b20
#define ReloadBackgroundPalettes target_02009b8c
#define SetSpriteAnimationIndex target_0200aa2c
#define LoadSceneCharResource target_0200aff0
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SeekControlAnimationToEnd target_0200e360
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetWidgetOffsetX target_0200f828
#define SetControlOffsetYAndRefreshAlt target_0200f888
#define AttachChildToVector_02010eb0 target_02010eb0
#define AttachSpriteWidgetToVector target_020114b0
#define SetSpriteAnimParams target_020118bc
#define SetEntryAnimation target_02011960
#define BuildTextGlyphs target_020123a0
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define GetRecordSlotData target_02032274
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define IsSceneEnabled target_02039dbc
#define NNS_G2dFontInitAuto target_02089fc4
#define ReleaseSceneBuffers target_021df180
#define DrawRecordSlotPreview target_021df540
#define SetRecordLabelsAndPalettes target_021df664
#define SetAllListWidgetsEnabled target_021df840
#define UpdateTransferCountDisplay target_021df880
#define OpenProfileEntryScreen target_021dff2c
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
extern M2C_UNK target_01ffe200;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b0c;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021df94c;
extern M2C_UNK target_021df95c;
extern M2C_UNK target_021dfa68;
extern M2C_UNK target_021dfae0;
extern M2C_UNK target_021dfea0;
extern M2C_UNK target_021dfea8;
extern M2C_UNK target_021dfebc;
extern M2C_UNK ActivateButtonAndResetCursorH;
extern M2C_UNK target_021dfedc;
extern M2C_UNK ResetObjectAndPlaySound_B;
extern M2C_UNK target_021dfef4;
extern M2C_UNK target_021dff08;
extern M2C_UNK target_021dff18;
extern M2C_UNK SelectEntryAndPlaySound;
extern M2C_UNK AnimateSoundSlotSelection;
extern s32 NextMicrogameRandomValue();
extern s32 InitCanvasSurface();
extern s32 ReleaseImageBuffer();
extern s32 FillBufferRange();
extern s32 DrawScaledTileMask();
extern s32 LoadFile();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 DestructSceneBase();
extern s32 ApplyDisplaySettings();
extern s32 ApplySpriteIfEnabled();
extern s32 CheckFileExistsWhenIdle();
extern s32 FreeDynamicBuffer();
extern s32 LoadPaletteData();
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
extern s32 LoadTileResourceAt();
extern s32 DrawTiledWindow();
extern s32 LoadScreenTilemap();
extern s32 FillTileGrid();
extern s32 ResetBackgroundLayers();
extern s32 ReloadBackgroundPalettes();
extern s32 SetSpriteAnimationIndex();
extern s32 LoadSceneCharResource();
extern s32 LoadAndRegisterPaletteFile();
extern s32 LoadAndRegisterTextureFile();
extern s32 StartWidgetMotionDefault();
extern s32 StartWidgetMotion();
extern s32 UpdateAnimationTimer();
extern s32 SeekControlAnimationToEnd();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetWidgetOffsetX();
extern s32 SetControlOffsetYAndRefreshAlt();
extern s32 AttachChildToVector_02010eb0();
extern s32 AttachSpriteWidgetToVector();
extern s32 SetSpriteAnimParams();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 BuildTextGlyphs();
extern s32 InitPreviewDescriptor();
extern s32 GetSpriteTileOffsetForEngine();
extern s32 DrawTileGraphicToLayers();
extern s32 GetRecordSlotData();
extern s32 InitializeScenePromptControls();
extern s32 DestroySceneWidgetResources();
extern s32 IsSceneEnabled();
extern s32 NNS_G2dFontInitAuto();
extern s32 target_021a0ad0;
extern s32 ReleaseSceneBuffers();
extern s32 DrawRecordSlotPreview();
extern s32 SetRecordLabelsAndPalettes();
extern s32 SetAllListWidgetsEnabled();
extern s32 UpdateTransferCountDisplay();
extern s32 target_021df99c;
extern s32 target_021dfb20;
extern s32 OpenProfileEntryScreen;
extern s32 target_021dff3c;
extern s32 target_021dff4c;

void StartSceneFadeAndSetPos(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x3158), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021dfa68, s32 *, 0x20);
        point.y = VOL_FIELD(&target_021dfa68, s32 *, 0x24) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x320C)) = point;
    }
}
