/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartCanvasScrollYNegative ov017_021ea1c4_usa_recovered_operand
#define _s32_div_f target_020b3f68
#define ApplySpriteOnce target_02005bbc
#define ActivateButtonAndPlaySound target_02037bd4
#define ClampInt_021e4664 target_021e4664
#define CountUtf8Characters target_02001174
#define IsSceneEnabled target_02039dbc
#define IsIdle target_0208dea0
#define DynamicCast target_020b6384
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define GetGraphicsToolPaletteOffset target_021f5de8
#define GetBrushSizeIndex target_021f5e64
#define CheckGraphicsToolRestriction target_021f5f7c
#define GetMessageString target_0200c3cc
#define DrawSelectionFrame target_021f2d0c
#define FillBufferRange target_01ff8398
#define LoadTwoResources target_0200136c
#define PlaySoundEffect target_02005ba4
#define StartScreenFadeOnce target_02005f30
#define ResetMenuSoundState target_02005f8c
#define SetSpriteAnimationIndex target_0200aa2c
#define StartAnimationSimple target_0200d730
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define SelectNodeEntry target_02011cc8
#define ResetAllNodeEntries target_02011d3c
#define InitCanvasEffectBuffers target_020152f8
#define InitCanvasDisplacementField target_02015bb4
#define AllocCanvasFillBuffer target_020162e4
#define AnimatePromptTextFromTable target_02037cf8
#define AnimatePromptText target_0203956c
#define NNS_SndHeapLoadState target_0208dd2c
#define ApplyGraphicsEditorToolMode target_021e6d18
#define WrapValueToRange target_021e98b0
#define RefreshGraphicsSelectionView target_021ef75c
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define SaveCanvasUndoSnapshot target_021f1a80
#define ApplyGraphicsSelection target_021f1dd4
#define RenderStampListIcons target_021f20c4
#define LoadStampSheetAndRenderIcons target_021f2358
#define RenderTextStampGlyphs target_021f266c
#define LoadImageResourceToSprite target_021f293c
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define PlayGraphicsEditorChangeSound target_021f3434
#define SetZoomLevelIcon target_021f3518
#define UpdateToggleButtonFrame1DDFC target_021f4250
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
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021ff8da;
extern M2C_UNK target_021ff8e4;
extern M2C_UNK target_02202600;
extern s16 target_021a2b78;
extern s32 *target_0219f040;
extern s32 target_020c0544;
extern s32 target_020c0588;
extern s32 target_021a2760;
extern s32 target_021a2c88;
extern s32 target_022052c4;
extern s32 target_022054fc;
extern s32 target_0220550c;
extern u32 target_021a2bb4;
extern u32 target_021a2c94;
s32 CountUtf8Characters(u8 *);
s32 IsSceneEnabled(void);
s32 IsIdle(s32, s32);
s32 _s32_div_f(s32, s32);
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
s32 FinishGraphicsToolStep_021f4ea4(void *);
s32 GetGraphicsToolPaletteOffset(void *);
s32 GetBrushSizeIndex(void *);
s32 CheckGraphicsToolRestriction(void *);
s8 * GetMessageString(M2C_UNK *, s32);
u32 DrawSelectionFrame(void *);
void FillBufferRange(void *, s32);
void LoadTwoResources(M2C_UNK *);
void PlaySoundEffect(void *, s32);
void ApplySpriteOnce(void *, s32);
void StartScreenFadeOnce(void *, s32);
void ResetMenuSoundState(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void StartAnimationSimple(void *, s32, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetEntryAnimation(void *, s32, s32);
void SelectNodeEntry(void *, s16);
void ResetAllNodeEntries(void **);
void InitCanvasEffectBuffers(void *, s32, M2C_UNK *);
void InitCanvasDisplacementField(void *, s32);
void AllocCanvasFillBuffer(void *, s32);
void ActivateButtonAndPlaySound(void *, void *, u8, s32, s32);
void AnimatePromptTextFromTable(void *, void *, s32, s32);
void AnimatePromptText(void *, s32, s32);
void NNS_SndHeapLoadState(s32 *, s32);
void ClampInt_021e4664(s32 *, s32, s32);
void ApplyGraphicsEditorToolMode(void *);
void WrapValueToRange(s32 *, s32, s32);
void RefreshGraphicsSelectionView(void *);
void ClampCanvasScrollAndUpdateArrows(void *);
void SaveCanvasUndoSnapshot(void *);
void ApplyGraphicsSelection(void *);
void RenderStampListIcons(void *);
void LoadStampSheetAndRenderIcons(void *);
void RenderTextStampGlyphs(void *);
void LoadImageResourceToSprite(void *, M2C_UNK *);
void target_021f311c(void *);
void DrawGraphicsEditorBrushPanel_021f33b0(void *);
void PlayGraphicsEditorChangeSound(void *);
void SetZoomLevelIcon(void *);
void UpdateToggleButtonFrame1DDFC(void *);

void StartCanvasScrollYNegative(void *arg0, void *arg1) {
    s32 temp_r2;
    s32 temp_r4;
    u32 temp_r0;

    if (((u32) (M2C_FIELD(arg1, u8 *, 0x21) << 0x19) >> 0x1F) == 0) {
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x1DD78) = -1;
    M2C_FIELD(arg0, s8 *, 0x1CDA0) = 0;
    ActivateButtonAndPlaySound(arg0, arg1, 0U, 1, 0);
    ApplySpriteOnce(arg0 + 0x2B7C, 0xA7);
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1DD58);
    temp_r0 = (temp_r4 - M2C_FIELD(arg0, s32 *, 0x1DD60)) + _s32_div_f(M2C_FIELD(arg0, s32 *, 0x1DDE0) << 0xC, M2C_FIELD(arg0, s32 *, 0x1DD98));
    temp_r2 = (s32)temp_r0 / 2;
    ClampInt_021e4664(arg0 + 0x1DD50, temp_r2, temp_r4 - (temp_r2));
}
