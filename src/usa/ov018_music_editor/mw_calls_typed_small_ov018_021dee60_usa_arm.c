/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpritePosition_021dee60 ov018_021dee60_usa_call
#define ClearSceneFields ov018_021df454_usa_body
#define DestructInstrumentPickerPanel ov018_021e0a34_usa_call
#define HideEditorPromptPanel_021e262c ov018_021e262c_usa_call
#define ShowEditorPromptPanel_021e2674 ov018_021e2674_usa_call
#define ShowMusicControlsAndEnable ov018_021e26bc_usa_call
#define ShowMusicControlsAndDisable ov018_021e26f4_usa_call
#define PlaySoundAndStartPanelAnim ov018_021e6cac_usa_call
#define GetTouchYRelative_021e6d90 ov018_021e6d90_usa_call
#define ShowSoundPanelControls ov018_021e7714_usa_call
#define ShowSoundPanelControl ov018_021e7868_usa_call
#define ResetEditorPanelState ov018_021e7a1c_usa_call
#define SwapBytes ov018_021e81bc_usa_body
#define DoNothing_021e8f00 ov018_021e8f00_usa_call
#define ResetSelectionIndex ov018_021e8f1c_usa_body
#define SetControlVisibility target_0200ea20
#define SetMotionReverse target_0200ee2c
#define DestroyArray target_020b6020
#define DestructImageBuffer target_01ff81fc
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ConfigureScoreWindow target_021ea214
#define DestructDisplayContainer target_02012908
#define ReturnMessageBar target_02039864
#define GetTouchHistoryEntry target_02005950
#define DestroySoundHandle target_02005b70
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define DestructDisplayContainerBase target_02011b80
#define ResetPromptText target_02039548
#define SlideHelpTextIn target_02039834
#define SlideHelpTextOut target_0203984c
#define MemCopyAsm target_020956d8
#define HandleSoundPanelListTouch target_021e6d0c
#define MarkNoteEditorEdited target_021e9834
#define UpdateTrackIndicatorSprite target_021eb0cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructImageBuffer();
extern int GetTouchHistoryEntry();
extern int DestroySoundHandle();
extern int PlaySoundEffect();
extern int SetSpriteAnimationIndex();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int SetEntryAnimation();
extern int DestructDisplayContainerBase();
extern int DestructDisplayContainer();
extern int ResetPromptText();
extern int SlideHelpTextIn();
extern int SlideHelpTextOut();
extern int ReturnMessageBar();
extern int MemCopyAsm();
extern int DestroyArray();
extern int HandleSoundPanelListTouch();
extern int SetSoundEditorPanelFlags_021e6f48();
extern int MarkNoteEditorEdited();
extern int ConfigureScoreWindow();
extern int UpdateTrackIndicatorSprite();

void SetSpritePosition_021dee60(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  ClearSceneFields(int a1)
{
  int result;

  *(u32 *)(a1 + 33400) = 0;
  *(u32 *)(a1 + 908) = 0;
  result = a1 + 12288;
  *(u32 *)(result + 3556) = 0;
  return result;
}

int  DestructInstrumentPickerPanel(int a1)
{
  DestroySoundHandle(a1 + 33376);
  DestroyArray(a1 + 33344, 4, 8, 0x2005b70u);
  DestroyArray(a1 + 16048, 47, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 15832);
  DestroyArray(a1 + 1112, 40, 368, 0x2012898u);
  DestructDisplayContainer(a1 + 896);
  DestroyArray(a1 + 336, 14, 40, 0x1ff81fcu);
  DestructImageBuffer(a1 + 296);
  DestructImageBuffer(a1 + 256);
  DestructImageBuffer(a1 + 216);
  DestructDisplayContainerBase(a1);
  return a1;
}

int  HideEditorPromptPanel_021e262c(int a1)
{
  SetControlVisibility(a1 + 44244, 0);
  SetMotionReverse(a1 + 44612, 0);
  SlideHelpTextOut(a1);
  ReturnMessageBar(a1);
  *(u8 *)(a1 + 9190) = 0;
  return a1 + 0x2000;
}

int  ShowEditorPromptPanel_021e2674(int a1)
{
  SetControlVisibility(a1 + 44244, 1);
  SetMotionReverse(a1 + 44612, 1);
  ResetPromptText(a1);
  SlideHelpTextIn(a1);
  *(u8 *)(a1 + 9190) = 1;
  return a1 + 0x2000;
}

int  ShowMusicControlsAndEnable(int a1)
{
  *(u8 *)(a1 + 9412) = 1;
  SetControlVisibility(a1 + 12988, 0);
  return SetMotionReverse(a1 + 12620, 1);
}

int  ShowMusicControlsAndDisable(int a1)
{
  *(u8 *)(a1 + 9412) = 1;
  SetControlVisibility(a1 + 12988, 0);
  return SetMotionReverse(a1 + 12620, 0);
}

int  PlaySoundAndStartPanelAnim(int a1)
{
  HandleSoundPanelListTouch();
  PlaySoundEffect(a1 + 144508, 5);
  return SetSpriteAnimationIndex(a1 + 20244, 0x111u);
}

int  GetTouchYRelative_021e6d90(int a1)
{
  short v1;

  v1 = *(u16 *)(a1 + 18);
  return (short)(*(u16 *)(GetTouchHistoryEntry(0x20c97d8u) + 2) - v1);
}

int  ShowSoundPanelControls(int a1)
{
  int result;

  SetControlVisibility(a1 + 18724, 1);
  ConfigureScoreWindow(a1);
  SetSoundEditorPanelFlags_021e6f48(a1, 0);
  result = *(unsigned char *)(a1 + 178040);
  if ( *(u8 *)(a1 + 178040) != 0 )
    return SetEntryAnimation(a1 + 12988, 1, 0);
  return result;
}

int  ShowSoundPanelControl(int a1)
{
  SetControlVisibility(a1 + 18724, 1);
  ConfigureScoreWindow(a1);
  return SetSoundEditorPanelFlags_021e6f48(a1, 0);
}

int  ResetEditorPanelState(int a1)
{
  *(u8 *)(a1 + 179816) = 0;
  SetSoundEditorPanelFlags_021e6f48(a1, 0);
  SetControlVisibility(a1 + 18724, 1);
  MemCopyAsm(a1 + 0x2bbd1u, a1 + 0x2bbd1u - 552, 276);
  MarkNoteEditorEdited(a1);
  ConfigureScoreWindow(a1);
  UpdateTrackIndicatorSprite(a1);
  return ReturnMessageBar(a1);
}

void SwapBytes(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile s8 *)arg0;
    u32 v1 = *(volatile s8 *)arg1;
    *(volatile u8 *)arg0 = v1;
    *(volatile u8 *)arg1 = v0;
}

void DoNothing_021e8f00(void)
{
}

int  ResetSelectionIndex(int a1)
{
  int result;

  result = a1 + 176128;
  *(u32 *)(result + 1884) = -1;
  return result;
}
