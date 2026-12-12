/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEditorFrameButtons ov019_022042d4_usa_ast
#define SetEntryAnimation target_02011960
#define GetSpriteTileNumber target_0200aa84
#define GetObjectAnimationByte16 target_02031458
#define FillBufferRange target_01ff8398
#define CopyTilesWithDefault target_01ff87cc
#define SetControlVisibility target_0200ea20
#define GetEditorToolbarOffset target_02203634
#define _s32_div_f target_020b3f68
#define SetCanvasPixel target_01ff89bc
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define SnapWidgetToAbsolutePosition target_0200ef04
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEditorListControlsVisibility target_02034430
#define HideEditorPanelWithMotion target_02039864
#define ClampInt_021e93b8 target_021e93b8
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorListTilemap_021f7bf8 target_021f7bf8
#define LoadEditorPanelTilemap_021f7c94 target_021f7c94
#define PositionEditorPanel_0220421c target_0220421c
#define SetEditorInputMode2 target_02204418
#define AnimateEditorPanel target_0220484c
#define TransitionEditorMode target_02204984
#define AnimateEditorControl target_02204bf0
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
extern M2C_UNK target_021cad24;
extern M2C_UNK target_0220b5e0;
extern s32 target_021a2c24;
s16 GetEditorToolbarOffset(void *);
s32 GetSpriteTileNumber(void *);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 target_021f1b0c(void *, s32, s32, s32);
void FillBufferRange(void *, s32);
void CopyTilesWithDefault(void *, s32, s32);
void SetCanvasPixel(void *, s32, s32, u8);
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void StartWidgetMotionDefault(s16, u8, s32, s32, s32, s32);
void StartWidgetMotion(s16, u8, u8, s32, s32, s32, s32);
void UpdateAnimationTimer(void *);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetAnimationCallback(void *, s32, s32, s32);
void SnapWidgetToAbsolutePosition(void *);
void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
void SetEntryAnimation(void *, s32, s32);
void SetEditorListControlsVisibility(void *, s32);
void HideEditorPanelWithMotion(void *);
void ClampInt_021e93b8(s32 *, s32, s32);
void target_021f33e4(void *, s32, s32, s32);
void LoadEditorPanelTiles_Surface25A0(void *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(void *, s32, s32, s32, s32);
void LoadEditorListTilemap_021f7bf8(void *);
void LoadEditorPanelTilemap_021f7c94(void);
void target_021fbc8c(void *, s32, s32);
void PositionEditorPanel_0220421c(void *, s32, s32);
void SetEditorInputMode2(void);
void AnimateEditorPanel(void *);
void TransitionEditorMode(void *);
void AnimateEditorControl(void *);


void RefreshEditorFrameButtons(void *arg0, s32 arg1)
{
  s32 temp_r8;
  s32 var_r2;
  s32 var_r9;
  FillBufferRange(arg0 + 0x2898, 1);
  CopyTilesWithDefault(arg0 + 0x2898, 0x28, GetSpriteTileNumber(arg0 + 0xE8D0) << 7);
  *((s32 *) (((u8 *) arg0) + 0xFE34)) = 0;
  SetEntryAnimation(arg0 + 0x10630, 0, arg1);
  SetControlVisibility(arg0 + 0x10630, 1);
  temp_r8 = GetObjectAnimationByte16(*((s32 *) (((u8 *) (&target_021cad24)) + 0xB2C)), *((s32 *) (((u8 *) arg0) + 0x2B768)), *((s32 *) (((u8 *) arg0) + 0x2B818)));
  var_r9 = 0;
  do
  {
    if (var_r9 < temp_r8)
    {
      var_r2 = 0;
    }
    else
    {
      var_r2 = 8;
    }
    SetEntryAnimation((void *) (((var_r9 + 6) * 0x170) + ((s32) (arg0 + 0xFF00))), 0, var_r2);
    var_r9 += 1;
  }
  while (var_r9 < 4);
  SetEntryAnimation(arg0 + 0x10D60, 0, *((s32 *) (((u8 *) arg0) + 0x2B7FC)));
}



