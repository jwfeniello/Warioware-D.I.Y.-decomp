/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowLessonHint1 ov019_021e80c0_usa_SetupEditorControl
#define ShowButtonStateAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
/* NAMES END */

#include "generated/ov019_editor_panel.h"
extern "C" {
void ShowButtonStateAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
extern u8 gMessageBank[], gSaveManagerHigh[];
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_TILEMAP_9 0x299c      /* tilemaps[9] */

/* Button handler: animates the button and shows message 0x140015 plus the
 * word at data_021cad24 + 0xB54 on tilemap 9, in a prompt with one answer
 * (callback 105, as a member of the scene control). */
extern "C" void ShowLessonHint1(u8 *editor, int button) {
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  int text = GetMessageString(gMessageBank,
                              *(int *)(gSaveManagerHigh + 0xb54) + 0x140015);
  SizePromptToText(editor, editor + EDITOR_TILEMAP_9, text, 640, 1, 11, 12, 20);
  MemberCallbackRecord p = gMicrogameEditorCallbacks[105];
  p.encodedThisAdjustment -= 112;
  ShowPromptSingleA(editor, p, gNoCallback);
}
