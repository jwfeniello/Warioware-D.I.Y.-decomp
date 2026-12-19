/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressSetupExitButton ov019_021e7f18_usa_SetupPanelPrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
#define SetEditorPanelInputDisabled target_021e31d0
#define StopSoundHandle_02005be0 target_02005be0
#define ResetEditorIdleTimer target_02039d3c
#define gMicrogameEditorCallbacks target_0220b5e0
/* NAMES END */

#include "generated/ov019_editor_panel.h"
extern "C" {
extern MemberCallbackRecord gNoCallback;
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ShowPromptChoice2(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void SetEditorPanelInputDisabled(u8 *, int), StopSoundHandle_02005be0(u8 *, int),
    ResetEditorIdleTimer(u8 *);
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_SOUND_29E0 0x29e0     /* sound29E0 */
#define EDITOR_TILEMAP_10 0x29b0     /* tilemaps[10] */

/* Callback `index` of the editor's table as a member of the scene control
 * at 0x38 (the this adjustment is stored doubled: 112 = 2 x 0x38). */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = gMicrogameEditorCallbacks[index];
  p.encodedThisAdjustment -= 112;
  return p;
}
/* Button handler: animates the button, blocks the panels, stops
 * sound29E0 and asks message 0x140014 on tilemap 10 with callbacks 108
 * and 107 (probably yes and no), then resets the idle timer. */
extern "C" void PressSetupExitButton(u8 *editor, int button) {
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  SetEditorPanelInputDisabled(editor, 1);
  StopSoundHandle_02005be0(editor + EDITOR_SOUND_29E0, 0);
  SizePromptToText(editor, editor + EDITOR_TILEMAP_10,
                  GetMessageString(gMessageBank, 0x140014), 640, 1, 11, 12,
                  20);
  ShowPromptChoice2(editor, 0, panelCallback(108), panelCallback(107),
                  gNoCallback, gNoCallback, gNoCallback);
  ResetEditorIdleTimer(editor);
}
