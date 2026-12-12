/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupEditorControl_021e8188 ov019_021e8188_usa_SetupEditorControl
#define ActivateButtonAndPlaySound target_02037bd4
#define SizePromptToText target_020388fc
#define ConfigurePromptWindow_02038514 target_02038514
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define gSaveManagerHigh target_021cad24
#define gNoCallback target_020bfc00
/* NAMES END */

#include "src/guided_codegen/usa/ov019_editor_panel.h"
extern "C" {
void ActivateButtonAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ConfigurePromptWindow_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int GetMessageString(u8 *, int);
extern u8 gMessageBank[], gSaveManagerHigh[];
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_TILEMAP_9 0x299c      /* tilemaps[9] */

/* Button handler: animates the button and shows message 0x140035 plus the
 * word at data_021cad24 + 0xB54 on tilemap 9, in a prompt with one answer
 * (callback 224, as a member of the scene control). */
extern "C" void SetupEditorControl_021e8188(u8 *editor, int button) {
  ActivateButtonAndPlaySound(editor, button, 0, 1, 0);
  int text = GetMessageString(gMessageBank,
                              *(int *)(gSaveManagerHigh + 0xb54) + 0x140035);
  SizePromptToText(editor, editor + EDITOR_TILEMAP_9, text, 640, 1, 11, 12, 20);
  MemberCallbackRecord p = target_0220b5e0[224];
  p.encodedThisAdjustment -= 112;
  ConfigurePromptWindow_02038514(editor, p, gNoCallback);
}
