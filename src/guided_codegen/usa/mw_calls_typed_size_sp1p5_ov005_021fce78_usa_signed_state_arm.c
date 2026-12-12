/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferSelectionAnimation ov005_021fce78_usa_signed_state
#define SetEntryAnimation target_02011960
#define SetAnimationTotalDuration target_0200ac00
#define UpdateTransferChoiceWidgets target_02201a5c
#define ActivateButtonAndPlaySound target_02037bd4
#define IsValidArchiveHeader target_0202da58_a2
#define _s32_div_f target_020b3f68_a3
#define GetSpriteTileNumber target_0200aa84
#define FindRecordSlotIndex target_0202daa4
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define IsTransferPromptFinished target_02203400
#define SeekControlAnimationToEnd target_0200e360
#define ConstructImageBuffer target_01ff81c4_a4
#define SetControlVisibility target_0200ea20_a6
#define SetAnimationActive target_0200ee2c_a6
#define DrawTileGraphicToLayers target_020169b0_a7
#define IncrementRecordCounter33E0AndInit target_0202b318_a2
#define IncrementRecordCounter33ECAndInit target_0202b380_a2
#define WriteEditedText_0203b55c target_0203b55c_a4
#define SampleRuleBackgroundPreview target_021e16e8_a8
#define InitializeSceneSelectionWidgets target_021e2abc_a3
#define ConfigureSceneDisplayWindow target_021e4064_a3
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define FillTilemapRange target_02008e20
#define DrawTiledWindow target_0200910c
#define RestartControlAnimation target_0200f274
#define InitPreviewDescriptor target_02016854
#define IncrementSaveCountersAndUpdate target_0202b3e8
#define DrawScaledObjectFrame target_0202ce24
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define SetSceneRecordIconByMode target_021e07a8
#define UpdateSceneRecordProgress target_021e0810
#define InitSelectedSceneRecordWidget target_021e0984
#define DrawSceneEditTextLabels_021e1dd8 target_021e1dd8
#define ConfigureSceneDisplayControls target_021e296c
#define UpdateSceneSelectionPalette target_021e3268
#define UpdateSceneSelectionWidget target_021e3358
#define RefreshScenePaletteWidgets target_021e3684
#define UpdateScenePaletteButton target_021e37c4
#define OpenTextPreviewEditor target_021e3dec
#define SortAndRefreshTransferRecordColumn target_021f5310
#define SetTransferRecordActionButtons target_021f5a68
#define ProcessTransferCompressionBuffer target_022032f0
#define ReleaseTransferBufferLock target_02203438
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


M2C_UNK SetAnimationTotalDuration();
M2C_UNK SetEntryAnimation();
M2C_UNK ActivateButtonAndPlaySound();
M2C_UNK UpdateTransferChoiceWidgets();
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021e2c00;
extern M2C_UNK target_021e53f0;
extern M2C_UNK target_021edb50;
extern s32 target_021a2bec;
extern s32 target_021a2c24;
extern s32 target_021a2c34;
extern s32 target_021a2c90;
extern s32 target_021a2ca0;
extern s32 target_021a2d24;
extern s32 target_021b5d24;
extern s8 *target_021a2b90;
extern u8 target_021b5d40;
s32  IsValidArchiveHeader(void *, s32);
s32  _s32_div_f(s32, s32, s32);
s32 GetSpriteTileNumber(void *);
s32 target_0202da58(void *);
s32 FindRecordSlotIndex(void *, void *);
s32 OS_CreateThread(void *, M2C_UNK *, s32, void *, s32, s32);
s32 WakeThreadLocked(void *);
s32 target_020b3f68(s32, s32);
s32 IsTransferPromptFinished(void *);
u32 SeekControlAnimationToEnd(void *);
void  ConstructImageBuffer(void *, s32, s32, s32);
void  SetControlVisibility(void *, s32, s32, s32, s32, s32);
void  SetAnimationActive(void *, s32, s32, s32, s32, s32);
void  DrawTileGraphicToLayers(void *, s32, s32, s32, u8, s32, s32);
void  IncrementRecordCounter33E0AndInit(s32, s32);
void  IncrementRecordCounter33ECAndInit(s32, s32);
void  WriteEditedText_0203b55c(void *, u8 *, s32, s32);
void  SampleRuleBackgroundPreview(void *, void *, s32, s32, s32, s32, s32, s32);
void  InitializeSceneSelectionWidgets(s32, s32, s32);
void  ConfigureSceneDisplayWindow(void *, u32, s32);
void * DestructImageBuffer(void *);
void InitCanvasSurface(void *, s32, u32);
void FillBufferRange(void *, s32);
void DrawGlyphWithDefault(void *, s32, s32);
void FillTilemapRange(void *, u16);
void DrawTiledWindow(void *, u32, u32, s32, s32, void *);
void target_0200ee2c(void *, s32);
void RestartControlAnimation(void *, u16);
void InitPreviewDescriptor(void *, void *, s32, s16);
void IncrementSaveCountersAndUpdate(M2C_UNK *);
void DrawScaledObjectFrame(s32, M2C_UNK *, s32, s32, s32, s32, s32, u32, u32, s32);
void ComputeRecordChecksum(void *);
void ComputeSaveRecordChecksum(void *);
void SetSceneRecordIconByMode(void *);
void UpdateSceneRecordProgress(void *);
void InitSelectedSceneRecordWidget(void *);
void DrawSceneEditTextLabels_021e1dd8(void *);
void ConfigureSceneDisplayControls(void *);
void UpdateSceneSelectionPalette(void *, s32);
void UpdateSceneSelectionWidget(void *, s32);
void RefreshScenePaletteWidgets(void *, s32);
void UpdateScenePaletteButton(void *, s32);
void OpenTextPreviewEditor(void *);
void SortAndRefreshTransferRecordColumn(void *, s32);
void SetTransferRecordActionButtons(void *, s32);
void ProcessTransferCompressionBuffer(void *);
void ReleaseTransferBufferLock(void *);

void SetTransferSelectionAnimation(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK var_r1;
    s32 temp_r1;
    s32 temp_r4;
    s32 var_r6;
    s32 var_r7;

    var_r6 = 0;
    switch (arg1) {
    case 0:
        break;
    case 2:
        var_r6 = 2;
        break;
    case 1:
        var_r6 = 1;
        break;
    }
    var_r7 = 0;
    do {
        if (arg3 != 0) {
            var_r1 = 2;
        } else {
            var_r1 = 0;
        }
        SetEntryAnimation((var_r7 * 0x170) + (arg0 + 0x1054C), var_r1, 0);
        var_r7 += 1;
    } while (var_r7 <= 2);
    temp_r1 = arg0 + 0x1054C;
    if (arg2 != 0) {
        UpdateTransferChoiceWidgets(arg0, (var_r6 * 0x170) + temp_r1, 1, 1);
    } else {
        temp_r4 = (var_r6 * 0x170) + temp_r1;
        SetEntryAnimation(temp_r4, 1, 0);
        SetAnimationTotalDuration(temp_r4 + 0xC8);
    }
    M2C_FIELD(arg0, u8 *, 0x10494) = (u8) ((M2C_FIELD(arg0, u8 *, 0x10494) & ~0x80) | (((u32)arg3 << 31) >> 24));
}
