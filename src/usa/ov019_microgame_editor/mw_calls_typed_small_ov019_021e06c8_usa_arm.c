/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_021e06c8 ov019_021e06c8_usa_call
#define ShutdownAndClearFlag ov019_021e0760_usa_call
#define SetPendingFlag ov019_021e077c_usa_body
#define ClampUnsigned_021e389c ov019_021e389c_usa_call
#define SetPlaybackSpeedFields ov019_021e45fc_usa
#define CancelEditorSelectionAndRefresh ov019_021e8404_usa_call
#define SelectEditorOptionFromControl ov019_021e8c84_usa_call
#define SelectEditorItemControl ov019_021e8d08_usa_call
#define EnterEditorFramePickerMode ov019_021e983c_usa_call
#define ResetEditorToolbarAnimations ov019_021e98ac_usa_call
#define ClampS16_021eb858 ov019_021eb858_usa_call
#define RefreshAnimationFramesAndHide ov019_021effe8_usa_call
#define SwapHalfwords_021f0844 ov019_021f0844_usa_body
#define GetTouchYRelative_021f0b50 ov019_021f0b50_usa_call
#define ConfirmEditorAddItem ov019_021f0b78_usa_call
#define GetEditorRemainingSpace ov019_021f0d64_usa_body
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
#define ResetAnimationIfActive target_0200e460
#define MoveDisplayObjectToObject target_0200f144
#define SetEntryAnimation target_02011960
#define RefreshEditorObjectToolbar target_021fd5b0
#define RefreshEditorFrameButtons target_022042d4
#define IsRuleItemLocked target_02206510
#define AdvanceSequenceCounter target_02001c50
#define GetTouchHistoryEntry target_02005950
#define PlaySoundIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
#define ReturnMessageBar target_02039864
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define LoadEditorRowTilesNext target_021f7370
#define LoadEditorPanelTiles3480 target_021f7684
#define LoadEditorOptionTilemap_021f80f8 target_021f80f8
#define RefreshAnimationFrameControls target_021f9654
#define RefreshArtSpeedButtons target_021fb548
#define OpenEditorArtChoice target_0220044c
#define ShowEditorModeButtons target_02203680
#define SetEditorInputMode1 target_022043bc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int AdvanceSequenceCounter();
extern int GetTouchHistoryEntry();
extern int PlaySoundIfEnabled();
extern int PlaySoundEffect();
extern int ResetAnimationIfActive();
extern int SetControlVisibility();
extern int MoveDisplayObjectToObject();
extern int SetEntryAnimation();
extern int ReturnMessageBar();
extern int ResetEditorIdleTimer();
extern int IsSaveFlag2ClearOrEditLocked();
extern int target_021f0d64();
extern int LoadEditorRowTilesNext();
extern int LoadEditorPanelTiles3480();
extern int LoadEditorOptionTilemap_021f80f8();
extern int RefreshAnimationFrameControls();
extern int RefreshArtSpeedButtons();
extern int RefreshEditorObjectToolbar();
extern int OpenEditorArtChoice();
extern int ShowEditorModeButtons();
extern int RefreshEditorFrameButtons();
extern int SetEditorInputMode1();
extern int IsRuleItemLocked();

void DoNothing_021e06c8(void)
{
}

int  ShutdownAndClearFlag(int a1)
{
  ReturnMessageBar();
  *(u8 *)(a1 + 9190) = 0;
  return a1 + 0x2000;
}

int  SetPendingFlag(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u8 *)(result + 998) = 1;
  return result;
}

unsigned int  ClampUnsigned_021e389c(unsigned int result, unsigned int a2, unsigned int a3)
{
  if ( result < a2 )
    result = a2;
  if ( result > a3 )
    return a3;
  return result;
}

void SetPlaybackSpeedFields(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x3cu) = arg1;
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
}

int  CancelEditorSelectionAndRefresh(int a1)
{
  if ( *(u32 *)(a1 + 178196) != -1 )
    PlaySoundEffect(a1 + 10712, 6);
  *(u32 *)(a1 + 178196) = -1;
  RefreshEditorObjectToolbar(a1, 0, 0, 0);
  return ResetEditorIdleTimer(a1);
}

int  SelectEditorOptionFromControl(u32 *a1, int a2)
{
  int result;

  result = IsRuleItemLocked(a1, a1[44506], a1[44507], a1[44546]);
  if ( result == 0 )
  {
    a1[44542] = *(unsigned char *)(a2 + 188);
    MoveDisplayObjectToObject(a1 + 28764, a2, 8, 4);
    RefreshEditorFrameButtons(a1, 0);
    LoadEditorOptionTilemap_021f80f8(a1);
    RefreshArtSpeedButtons(a1);
    PlaySoundEffect(a1 + 2678, 14);
    return ResetEditorIdleTimer(a1);
  }
  return result;
}

int  SelectEditorItemControl(u32 *a1, int a2)
{
  int result;

  result = IsRuleItemLocked(a1, a1[44506], a1[44507], a1[44546]);
  if ( result == 0 )
  {
    a1[44543] = *(unsigned char *)(a2 + 188) - 3;
    MoveDisplayObjectToObject(a1 + 28856, a2, 8, 4);
    RefreshEditorFrameButtons(a1, 0);
    PlaySoundEffect(a1 + 2678, 14);
    return ResetEditorIdleTimer(a1);
  }
  return result;
}

int  EnterEditorFramePickerMode(int a1)
{
  int v2;
  int result;

  SetEditorInputMode1(a1);
  LoadEditorRowTilesNext(a1);
  LoadEditorPanelTiles3480(a1);
  *(u32 *)(a1 + 177972) = 3;
  AdvanceSequenceCounter(a1 + 177968, 0);
  OpenEditorArtChoice(a1, 0);
  v2 = ShowEditorModeButtons(a1);
  result = IsSaveFlag2ClearOrEditLocked(v2);
  if ( result != 0 )
    return PlaySoundIfEnabled(a1 + 10728, 0x169u);
  return result;
}

int  ResetEditorToolbarAnimations(int a1)
{
  RefreshEditorObjectToolbar(a1, 0, 0, 0);
  ResetAnimationIfActive(a1 + 13896);
  return ResetAnimationIfActive(a1 + 15736);
}

short * ClampS16_021eb858(short *result, int a2, int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}

int  RefreshAnimationFramesAndHide(int a1)
{
  RefreshAnimationFrameControls(a1);
  return SetControlVisibility(a1 + 67120, 0);
}

short * SwapHalfwords_021f0844(short *result, short *a2)
{
  short v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int  GetTouchYRelative_021f0b50(int a1)
{
  short v1;

  v1 = *(u16 *)(a1 + 18);
  return (short)(*(u16 *)(GetTouchHistoryEntry(0x20c97d8u) + 2) - v1);
}

int  ConfirmEditorAddItem(int a1)
{
  int result;

  result = target_021f0d64() >= 1;
  if ( result != 0 )
  {
    *(u32 *)(a1 + 178284) = *(u32 *)(a1 + 178264);
    SetEntryAnimation(a1 + 79152, 0, 1);
    SetEntryAnimation(a1 + 81360, 0, 1);
    return PlaySoundEffect(a1 + 10712, 207);
  }
  return result;
}

int  GetEditorRemainingSpace(u32 *a1)
{
  return a1[44568] - (a1[44569] + a1[44570]);
}
