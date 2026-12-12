/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateAnimationFrameButtonStates ov019_021eac24_usa_ast
#define GetObjectAnimationByte16 target_02031458
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define RefreshAnimationFrameControls target_021f9654
#define GetAbsoluteY target_0200eeec
#define RandomRangeInclusive_01ff80b4 target_01ff80b4
#define CheckFileExistsWhenIdle target_0200604c
#define CountActiveRuleEntries_0202dde8 target_0202dde8
#define CountActiveRuleEntries target_0202de40
#define CountPackedEntries target_0202de9c
#define IsObjectRuleSlotUsed target_02030a34
#define IsEditorRuleSet target_02030ad8
#define ClearObjectNameEntry target_02030f94
#define CountActiveMicrogameObjects target_020313b4
#define IsSceneEnabled target_02039dbc
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetMessageString target_0200c3cc
#define SeekControlAnimationToEnd target_0200e360
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
#define ApplyMicrogameObjectVelocity target_01ffd0e0
#define SetMicrogameObjectPosAndUpdateOthers target_01ffd8f4
#define SubmitMicrogameObjectPosition target_01ffdcbc
#define AdvanceSequenceCounter target_02001c50
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define FillTileRect_02008ec0 target_02008ec0
#define CopyTilemapRectangle target_0200906c
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define ResetAnimationIfActive target_0200e460
#define CloseControlIfOpen target_0200e4a4
#define SetWidgetPosition target_0200e560
#define SetAnimationActive target_0200ee2c
#define SetControlPositionAndRefresh target_0200ef44
#define UpdateEditorAnimationE8 target_02011910
#define SetEntryAnimationIfChanged target_02011994
#define InitPreviewDescriptor target_02016854
#define UpdateEditorObjectAnimationRecord target_02032fd8
#define DrawEditorPromptBackground target_02038ca0
#define HideEditorPanelWithMotion target_02039864
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEditorPanelInputDisabled target_021e31d0
#define SelectFirstEditorTab target_021e8274
#define ClampInt_021e93b8 target_021e93b8
#define ClampInt_021ea514 target_021ea514
#define ClampS16_021eb858 target_021eb858
#define DrawSpriteLabel_021f17e0 target_021f17e0
#define LoadEditorPanelTiles_Surface25A0 target_021f697c
#define LoadEditorPanelTiles_Surface25C8 target_021f69e8
#define LoadEditorPanelTiles1180 target_021f73c0
#define LoadEditorPanelTiles1400 target_021f7418
#define UpdateRuleTypeIconSprite target_021f7470
#define DrawRuleTypeIconSprite target_021f750c
#define DrawRuleSubtypeIconSprite target_021f75ac
#define LoadEditorPanelTiles3480 target_021f7684
#define LoadEditorPanelTiles3700 target_021f76dc
#define LoadEditorPromptTilemap_021f7b18 target_021f7b18
#define StartEditorObjectMotionPreview target_021f908c
#define SetEditorObjectPositionClamped target_021fb9cc
#define UpdatePopupSideArrows target_021fc800
#define UpdateRegionPopupButtons target_021fc8a0
#define SnapEditorRegionToGrid target_021fd3ac
#define RefreshEditorObjectToolbar target_021fd5b0
#define LoadEditorRecordControls target_021fdb88
#define OpenEditorListPanel target_021fde10
#define LoadEditorChoiceGrid target_021fe0d0
#define LoadEditorActionChoices target_021feafc
#define OpenEditorChoiceGridPanel target_021ffe5c
#define LoadEditorFramePicker target_0220044c
#define LoadEditorOptionFields target_02200694
#define LoadEditorObjectPosition target_022008d0
#define ResetEditorDragCursor target_022011e0
#define LoadEditorRegionBounds target_02201284
#define DrawEditorRegionPreviewBox target_022018bc
#define RefreshEditorCoordinateControls target_0220197c
#define OpenEditorRuleValuePanel target_02201c10
#define LoadEditorRegionMode target_02201d1c
#define LoadEditorRecordTimeline target_02202038
#define ConfigureSelectionPrompt_02202ad0 target_02202ad0
#define OpenEditorObjectSlotPanel target_02202c3c
#define PositionEditorList target_02203818
#define PositionEditorSelectionList target_02203fc4
#define PositionEditorPanel_022041c0 target_022041c0
#define PositionEditorPanel_02204278 target_02204278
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
extern M2C_UNK target_020ba9c0;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020c975c;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b5c;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_022089dc;
extern M2C_UNK target_0220b5e0;
extern s32 target_01ffe200;
extern s32 target_021a2760;
extern s32 target_021cb850;
extern u64 target_020b4174_pair();
s16 GetAbsoluteY(void *);
s32 RandomRangeInclusive_01ff80b4(M2C_UNK *, s32, s32);
s32 CheckFileExistsWhenIdle(void *, s32);
s32 CountActiveRuleEntries_0202dde8(s32);
s32 CountActiveRuleEntries(s32);
s32 CountPackedEntries(s32);
s32 IsObjectRuleSlotUsed(void *, s32, s32);
s32 IsEditorRuleSet(s32, s32);
s32 ClearObjectNameEntry(s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 IsSceneEnabled(void);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
s8 * GetMessageString(M2C_UNK *, s32);
u32 SeekControlAnimationToEnd(void *);
u32 ReadRuleBits(s32, s32, s32);
u32 ClampUnsigned_021e389c(u32, u32, u32);
void target_01ffc2e4(void **, s32);
void ApplyMicrogameObjectVelocity(void **, s32);
void SetMicrogameObjectPosAndUpdateOthers(void **, s32, s32, s32);
void SubmitMicrogameObjectPosition(void *, s32, s32, s32);
void AdvanceSequenceCounter(void *, s32);
void ApplySpriteIfEnabled(void *, s32);
void PlaySoundEffect(void *, s32);
void PlaySoundEffectAlt(void *, s32);
void ApplySpriteOnce(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void FillTileRect_02008ec0(void *, s32, s32, u32, u32, s32);
void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void ClearFlagAndRefresh_0200d49c(void *);
void ResetAnimationIfActive(void *);
void CloseControlIfOpen(void *);
void SetWidgetPosition(void *, s16, s16);
void SetControlVisibility(void *, s32);
void SetAnimationActive(void *, s32);
void SetControlPositionAndRefresh(void *, s16, s16);
void UpdateEditorAnimationE8(void *);
void SetEntryAnimation(void *, s32, s32);
void SetEntryAnimationIfChanged(void *, s32, s32);
void InitPreviewDescriptor(void *, void *, s32, s16);
void UpdateEditorObjectAnimationRecord(void *, s32, s32);
void DrawEditorPromptBackground(void *, void *, s32);
void HideEditorPanelWithMotion(void *);
void NNS_SndPlayerSetVolume(void **, s8);
void SetEditorPanelInputDisabled(void *, s32);
void SelectFirstEditorTab(void *, void *);
void ClampInt_021e93b8(s32 *, s32, s32);
void ClampInt_021ea514(s32 *, s32, s32);
void ClampS16_021eb858(s16 *, s32, s16);
void DrawSpriteLabel_021f17e0(void *, s8, void *, M2C_UNK *, s32);
void LoadEditorPanelTiles_Surface25A0(void *, s32, s32, s32, s32);
void LoadEditorPanelTiles_Surface25C8(void *, s32, s32, s32, s32);
void LoadEditorPanelTiles1180(void *);
void LoadEditorPanelTiles1400(void *);
void UpdateRuleTypeIconSprite(void *);
void DrawRuleTypeIconSprite(void *);
void DrawRuleSubtypeIconSprite(void *);
void LoadEditorPanelTiles3480(void *);
void LoadEditorPanelTiles3700(void *);
void LoadEditorPromptTilemap_021f7b18(void *, s32);
void StartEditorObjectMotionPreview(void *);
void RefreshAnimationFrameControls(void *);
void target_021f9724(void *);
void SetEditorObjectPositionClamped(void *, s16, s16, s32);
void UpdatePopupSideArrows(void *);
void UpdateRegionPopupButtons(void *);
void SnapEditorRegionToGrid(void *);
void RefreshEditorObjectToolbar(void *, s32, s32, s32);
void LoadEditorRecordControls(void *, s32);
void OpenEditorListPanel(void *, s32);
void LoadEditorChoiceGrid(void *, s32);
void LoadEditorActionChoices(void *, s32);
void OpenEditorChoiceGridPanel(void *, s32);
void LoadEditorFramePicker(void *, s32);
void LoadEditorOptionFields(void *, s32);
void LoadEditorObjectPosition(void *, s32);
void ResetEditorDragCursor(void *, s32);
void LoadEditorRegionBounds(void *, s32);
void DrawEditorRegionPreviewBox(void *);
void RefreshEditorCoordinateControls(void *, s32);
void OpenEditorRuleValuePanel(void *, s32);
void LoadEditorRegionMode(void *, s32);
void LoadEditorRecordTimeline(void *, s32);
void ConfigureSelectionPrompt_02202ad0(void *);
void OpenEditorObjectSlotPanel(void *, s32);
void PositionEditorList(void *);
void PositionEditorSelectionList(void *);
void PositionEditorPanel_022041c0(void *);
void PositionEditorPanel_02204278(void *, s32, s32);


void UpdateAnimationFrameButtonStates(void *arg0, void *arg1)
{
  s32 temp_r2;
  s32 temp_r8;
  s32 temp_r9;
  s32 var_r10;
  s32 var_r2;
  if ((((u32) ((*((u8 *) (((u8 *) arg1) + 0x20))) << 0x1C)) >> 0x1F) == 0)
  {
    return;
  }
  if ((((u32) ((*((u8 *) (((u8 *) arg0) + 0x10650))) << 0x1C)) >> 0x1F) != 0)
  {
    temp_r2 = *((s32 *) (((u8 *) arg1) + 0xC));
    if (((s32) (((s32) (temp_r2 + (((u32) (temp_r2 >> 0xB)) >> 0x14))) >> 0xC)) <= 0x14)
    {
      return;
    }
    RefreshAnimationFrameControls(arg0);
    SetControlVisibility(arg0 + 0x10630, 0);
    return;
  }
  temp_r8 = *((s32 *) (((u8 *) arg0) + 0x10FB8));
  temp_r9 = GetObjectAnimationByte16(*((s32 *) (((u8 *) (&target_021cad24)) + 0xB2C)), *((s32 *) (((u8 *) arg0) + 0x2B768)), *((s32 *) (((u8 *) arg0) + 0x2B818)));
  var_r10 = 0;
  do
  {
    if (var_r10 == temp_r8)
    {
      var_r2 = 4;
    }
    else
      if (var_r10 < temp_r9)
    {
      var_r2 = 0;
    }
    else
    {
      var_r2 = 8;
    }
    SetEntryAnimation((void *) (((var_r10 + 6) * 0x170) + ((s32) (arg0 + 0xFF00))), 0, var_r2);
    var_r10 += 1;
  }
  while (var_r10 < 4);
}



