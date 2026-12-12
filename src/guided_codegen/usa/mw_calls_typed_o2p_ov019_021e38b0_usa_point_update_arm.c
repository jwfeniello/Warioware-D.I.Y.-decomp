/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleEditorHideControlsButton ov019_021e38b0_usa_point_update
#define SetAnimationActive target_0200ee2c_a2
#define SetControlVisibility target_0200ea20_a2
#define gScreens target_020c94f4
#define FillTilemapRange target_02008e20_a2
#define gBgLayers target_021a0ad0
#define MoveWidgetToAbsolutePositionAlt target_0200f084_a5
#define SetEntryAnimation target_02011960_a3
#define ActivateButtonAndPlaySound target_02037bd4_a5
#define ShowPromptTextFromRecord target_02037d3c_a3
#define ResetEditorIdleTimer target_02039d3c_a1
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

extern u8 gScreens[];   /* background layer settings */
extern u8 gBgLayers[];   /* main-screen tile layers */
extern u8 target_021a0b0c[];
extern EditorCallback target_0220b5e0[];   /* the editor's member callbacks */
extern void FillTilemapRange(void *, u16);
extern void SetControlVisibility(void *, s32);
extern void SetAnimationActive(void *, s32);
extern void MoveWidgetToAbsolutePositionAlt(void *, s16, s32, u16, u8);
extern void SetEntryAnimation(void *, s32, s32);
extern void ActivateButtonAndPlaySound(s32, void *, u8, s32, s32);
extern void ShowPromptTextFromRecord(MicrogameEditor *, void *, s32);
extern void ResetEditorIdleTimer(MicrogameEditor *);

/* Touch handler of a toolbar button: animates
 * the button with a sound and shows its prompt text, clears the selected
 * rule, starts a panel transition (CONTROL_BUSY), hides rulePanel and
 * slides it to (0, 0) with callback 134 (this adjustment reduced by 0x70,
 * as in HandleEditorPromptButton) to run when it arrives, deactivates
 * toolbar controls 0, 1, 5, 23-25 and panels 55E8 and 63B0, resets the
 * entry animation of toolbar control 2, hides toolbar controls 26 and 27,
 * firstTabPanel and objectPanel, sets the two layer words at 0x64/0x70 of
 * the background settings to 2 and 3, clears both main-screen tile layers
 * and resets the idle timer. */
void HandleEditorHideControlsButton(MicrogameEditor *editor, void *button)

{
  ActivateButtonAndPlaySound((int)editor,button,0,1,0);
  ShowPromptTextFromRecord(editor,button,0);
  editor->rule = 0;
  editor->control.flags = editor->control.flags | CONTROL_BUSY;
  SetControlVisibility(&editor->rulePanel,0);
  MoveWidgetToAbsolutePositionAlt(&editor->rulePanel,0,0,8,4);
  {
      struct Point { int x,y; } point;
      point.x = target_0220b5e0[134].words[0];
      point.y = target_0220b5e0[134].words[1] - 0x70;
      *(struct Point *)&editor->rulePanel.onFinish = point;
  }
  SetAnimationActive(&editor->controls2AC8[0],0);
  SetAnimationActive(&editor->controls2AC8[1],0);
  SetAnimationActive(&editor->controls2AC8[5],0);
  SetAnimationActive(&editor->controls2AC8[23],0);
  SetAnimationActive(&editor->controls2AC8[24],0);
  SetAnimationActive(&editor->controls2AC8[25],0);
  SetAnimationActive(&editor->panel55E8,0);
  SetAnimationActive(&editor->panel63B0,0);
  SetEntryAnimation(&editor->controls2AC8[2],0,0);
  SetControlVisibility(&editor->controls2AC8[26],0);
  SetControlVisibility(&editor->controls2AC8[27],0);
  SetControlVisibility(&editor->firstTabPanel,0);
  SetControlVisibility(&editor->objectPanel,0);
  (*(u32 *)(gScreens+0x64)) = 2;
  (*(u32 *)(gScreens+0x70)) = 3;
  FillTilemapRange(gBgLayers,0);
  FillTilemapRange(target_021a0b0c,0);
  ResetEditorIdleTimer(editor);
  return;
}
