/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpritePosition_021e30a0 ov017_021e30a0_usa_call
#define InitScenePrompt ov017_021e46bc_usa_call
#define HideEditorPromptPanel_021e4724 ov017_021e4724_usa_call
#define ShowEditorPromptPanel_021e476c ov017_021e476c_usa_call
#define SwitchEditorSubPanel ov017_021e47b4_usa_call
#define GetTouchYRelative_021e5dbc ov017_021e5dbc_usa_call
#define SwapWords_021e5de4 ov017_021e5de4_usa_call
#define OnGraphicsMode7OptionSelected ov017_021e760c_usa_call
#define SetupAndHideControl ov017_021eb7f0_usa_call
#define ResetAndPlayAnimation_021eb940 ov017_021eb940_usa_call
#define OpenEditorGridPanel_021ec020 ov017_021ec020_usa_call
#define ClosePromptAndRestoreState ov017_021eca38_usa_call
#define ShowPromptText22 ov017_021ed460_usa_call
#define ShowPromptAndRefresh ov017_021ed494_usa_call
#define RefreshGraphicsEditorPrompt ov017_021ed558_usa_call
#define RefreshGraphicsEditorResources ov017_021ed5b0_usa_call
#define RestoreGraphicsHintTilemap ov017_021ed610_usa_call
#define ShowGraphicsToolPrompt ov017_021ed850_usa_call
#define ShowPromptText24 ov017_021ed9ec_usa_call
#define ShowPromptText23 ov017_021eda20_usa_call
#define ShowPromptText26 ov017_021edde4_usa_call
#define ShowPromptText25 ov017_021ede18_usa_call
#define GetMessageString target_0200c3cc
#define SetPromptTextImmediate target_02039814
#define RefreshGraphicsEditorState target_021eca68
#define SetMotionReverse target_0200ee2c
#define SetControlVisibility target_0200ea20
#define BuildTextToolImage target_021f0d50
#define RenderTextStampGlyphs target_021f266c
#define PlaySoundEffect target_02005ba4
#define GetTouchHistoryEntry target_02005950
#define StopSoundHandle_02005be0 target_02005be0
#define CopyTilemap target_02008fe0
#define ResetAnimationIfActive target_0200e460
#define JumpObjectMotionForward target_0200e4a4
#define GetDisplayChild target_0201168c
#define SetEntryAnimation target_02011960
#define SelectRadioButton target_02011cc8
#define InitializeScenePromptControls target_02035678
#define DestroySceneWidgetResources target_02035ad4
#define SetPromptTextFromTable target_02037cb4
#define ResetPromptText target_02039548
#define SlideHelpTextIn target_02039834
#define SlideHelpTextOut target_0203984c
#define ReturnMessageBar target_02039864
#define ResetEditorIdleTimer target_02039d3c
#define LoadGraphicsEditorResourceSet target_021e48c8
#define ResetButtonAndStopSound target_021eb6fc
#define ShowGraphicsEditorMainControls target_021eb960
#define OpenEditorGridPanel target_021ebca4
#define SetGraphicsEditorControlsFlag target_021ec958
#define SelectGraphicsFontSet target_021ed660
#define ApplyGraphicsSelection target_021f1dd4
#define DrawGraphicsEditorBrushPanel_021f33b0 target_021f33b0
#define PlaceGlyphMark target_021f36b8
#define UpdatePlayButtonIcon target_021f388c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int GetTouchHistoryEntry();
extern int PlaySoundEffect();
extern int StopSoundHandle_02005be0();
extern int CopyTilemap();
extern int GetMessageString();
extern int ResetAnimationIfActive();
extern int JumpObjectMotionForward();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int GetDisplayChild();
extern int SetEntryAnimation();
extern int SelectRadioButton();
extern int InitializeScenePromptControls();
extern int DestroySceneWidgetResources();
extern int SetPromptTextFromTable();
extern int ResetPromptText();
extern int SetPromptTextImmediate();
extern int SlideHelpTextIn();
extern int SlideHelpTextOut();
extern int ReturnMessageBar();
extern int ResetEditorIdleTimer();
extern int LoadGraphicsEditorResourceSet();
extern int ResetButtonAndStopSound();
extern int ShowGraphicsEditorMainControls();
extern int OpenEditorGridPanel();
extern int SetGraphicsEditorControlsFlag();
extern int RefreshGraphicsEditorState();
extern int SelectGraphicsFontSet();
extern int BuildTextToolImage();
extern int ApplyGraphicsSelection();
extern int RenderTextStampGlyphs();
extern int DrawGraphicsEditorBrushPanel_021f33b0();
extern int PlaceGlyphMark();
extern int UpdatePlayButtonIcon();
extern int FinishGraphicsToolStep_021f4ea4();

void SetSpritePosition_021e30a0(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  InitScenePrompt(int a1)
{
  DestroySceneWidgetResources();
  return InitializeScenePromptControls(a1);
}

int  HideEditorPromptPanel_021e4724(int a1)
{
  SetControlVisibility(a1 + 55480, 0);
  SetMotionReverse(a1 + 57320, 0);
  SlideHelpTextOut(a1);
  ReturnMessageBar(a1);
  *(u8 *)(a1 + 9190) = 0;
  return a1 + 0x2000;
}

int  ShowEditorPromptPanel_021e476c(int a1)
{
  SetControlVisibility(a1 + 55480, 1);
  SetMotionReverse(a1 + 57320, 1);
  ResetPromptText(a1);
  SlideHelpTextIn(a1);
  *(u8 *)(a1 + 9190) = 1;
  return a1 + 0x2000;
}

int  SwitchEditorSubPanel(int a1)
{
  *(u8 *)(a1 + 9412) = 1;
  SetControlVisibility(a1 + 37016, 0);
  SetMotionReverse(a1 + 37384, 0);
  return SetMotionReverse(a1 + 36648, 1);
}

int  GetTouchYRelative_021e5dbc(int a1)
{
  short v1;

  v1 = *(u16 *)(a1 + 18);
  return (short)(*(u16 *)(GetTouchHistoryEntry(0x20c97d8u) + 2) - v1);
}

int * SwapWords_021e5de4(int *result, int *a2)
{
  int v2;

  v2 = *result;
  *result = *a2;
  *a2 = v2;
  return result;
}

int  OnGraphicsMode7OptionSelected(int a1)
{
  int v2;
  int v3;

  ApplyGraphicsSelection(a1);
  FinishGraphicsToolStep_021f4ea4(a1);
  *(u32 *)(a1 + 118164) = 0;
  v2 = GetDisplayChild(a1 + 20772, *(short *)(a1 + 20986));
  SetPromptTextFromTable(a1, v2, 0);
  v3 = 0x1de20u;
  *(u16 *)(a1 + 0x1de20u) = 0;
  *(u32 *)(a1 + 122404) = 0;
  *(u32 *)(a1 + 122408) = 0;
  SelectRadioButton(a1 + 31740, *(short *)(a1 + v3));
  PlaceGlyphMark(a1);
  RenderTextStampGlyphs(a1);
  BuildTextToolImage(a1, 56);
  PlaySoundEffect(a1 + 11108, 5);
  return ResetEditorIdleTimer(a1);
}

int  SetupAndHideControl(int a1, int a2)
{
  ResetButtonAndStopSound(a1, a2);
  return StopSoundHandle_02005be0(a1 + 11140, 0);
}

int  ResetAndPlayAnimation_021eb940(int a1)
{
  ShowGraphicsEditorMainControls();
  return PlaySoundEffect(a1 + 11108, 35);
}

int  OpenEditorGridPanel_021ec020(int a1)
{
  OpenEditorGridPanel(a1);
  JumpObjectMotionForward(a1 + 97232);
  SetMotionReverse(a1 + 97232, 1);
  return ResetAnimationIfActive(a1 + 97232);
}

int  ClosePromptAndRestoreState(u8 *a1)
{
  SetGraphicsEditorControlsFlag(a1, 1);
  a1[118182] = a1[118181];
  a1[118181] = 0;
  return DrawGraphicsEditorBrushPanel_021f33b0(a1);
}

int  ShowPromptText22(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf0022u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState(a1);
}

int  ShowPromptAndRefresh(int a1)
{
  int v2;

  *(u8 *)(a1 + 122428) = *(u32 *)(a1 + 118196);
  BuildTextToolImage(a1, 56);
  v2 = GetMessageString(0x21a2760u, 0xf0021u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState((u8 *)a1);
}

int  RefreshGraphicsEditorPrompt(int a1)
{
  int v2;

  SetEntryAnimation(a1 + 42904, 0, 2 * *(u32 *)(a1 + 122420));
  RenderTextStampGlyphs(a1);
  v2 = GetMessageString(0x21a2760u, 0xf0020u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState((u8 *)a1);
}

int  RefreshGraphicsEditorResources(int a1)
{
  int v2;

  *(u32 *)(a1 + 122420) = (unsigned char)*(u32 *)(a1 + 118196);
  LoadGraphicsEditorResourceSet(a1);
  BuildTextToolImage(a1, 56);
  RenderTextStampGlyphs(a1);
  v2 = GetMessageString(0x21a2760u, 0xf001fu);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState((u8 *)a1);
}

int  RestoreGraphicsHintTilemap(int a1)
{
  int v2;

  CopyTilemap(0x21a0ae4u, 4, 7, a1 + 11048);
  v2 = a1 + 78400 + 368 * *(u32 *)(a1 + 122420);
  *(u32 *)(a1 + 122420) = -1;
  return SelectGraphicsFontSet(a1, v2);
}

int  ShowGraphicsToolPrompt(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf002du);
  SetPromptTextImmediate(a1, v2);
  RefreshGraphicsEditorState(a1);
  return UpdatePlayButtonIcon(a1, 0);
}

int  ShowPromptText24(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf0024u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState(a1);
}

int  ShowPromptText23(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf0023u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState(a1);
}

int  ShowPromptText26(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf0026u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState(a1);
}

int  ShowPromptText25(u8 *a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0xf0025u);
  SetPromptTextImmediate(a1, v2);
  return RefreshGraphicsEditorState(a1);
}
