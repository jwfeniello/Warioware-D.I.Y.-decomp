/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressEditorExitButton ov019_021e331c_usa_ast
#define gMicrogameEditorCallbacks target_0220b5e0
#define GetMessageString target_0200c3cc_a4
#define InitEditorLayout target_021e943c
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define ShowButtonStateAndPlaySound target_02037bd4
#define ShowSizedPromptChoice2 target_02038a28
#define SetEditorPanelInputDisabled target_021e31d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/microgame_editor.h"

extern EditorCallback gNoCallback;   /* the empty callback */
/* The editor's member callbacks (EditorCallbacks in rule_editor.h). */
extern EditorCallback gMicrogameEditorCallbacks[];
extern s32 gMessageBank;
extern s32 gEditLock;   /* edit permission */
s8 *  GetMessageString(void *, s32, s32, s32);
void ShowButtonStateAndPlaySound();
void ShowSizedPromptChoice2();
void SetEditorPanelInputDisabled();
void InitEditorLayout();

/* Touch handler of a prompt button: animates the button with a sound;
 * when nothing may be edited (edit permission 1) lays the editor out again,
 * otherwise blocks the panels and shows a two-answer prompt (message 0x140056, "Exit
 * from AI Assembly?") on tilemap 9 with callbacks 141 (InitEditorLayout) and 140 (CallWithFlagFalse) of the table,
 * probably yes and no.
 *
 * Each callback's this adjustment is reduced by 0x70: the table holds
 * scene member functions, and the prompt takes members of the scene
 * control at 0x38 (StopTrialPlay writes the same conversion as a
 * static_cast of a member pointer).
 * GetMessageString takes four arguments here (link name ..._a4); the last
 * two repeat values computed just before. */
void PressEditorExitButton(MicrogameEditor *editor, void *button)
{
  EditorCallback onYes;
  EditorCallback onNo;
  s32 yesAdjustment;
  s8 *message;
  ShowButtonStateAndPlaySound(editor, button, 0U, 1, 0);
  if (gEditLock == 1)
  {
    InitEditorLayout(editor);
    return;
  }
  SetEditorPanelInputDisabled(editor, 1);
  onNo.words[0] = gMicrogameEditorCallbacks[140].words[0];
  onNo.words[1] = gMicrogameEditorCallbacks[140].words[1] - 0x70;
  onYes.words[0] = gMicrogameEditorCallbacks[141].words[0];
  yesAdjustment = gMicrogameEditorCallbacks[141].words[1] - 0x70;
  onYes.words[1] = yesAdjustment;
  message = GetMessageString(&gMessageBank, 0x140056, yesAdjustment, gMicrogameEditorCallbacks[141].words[0]);
  ShowSizedPromptChoice2(editor, editor->tilemaps[9], (s32) message, 0x280, onYes, onNo, gNoCallback);
}
