
#include "generated/ov019_editor_panel.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
extern "C" {
void ShowButtonStateAndPlaySound(u8 *, int, int, int, int),
    SizePromptToText(u8 *, u8 *, int, int, int, int, int, int),
    ShowPromptSingleA(u8 *, MemberCallbackRecord, MemberCallbackRecord);
extern u8 gSaveManagerHigh[];
}
/* This file uses ov019_editor_panel.h, whose EditorControl class clashes
 * with wwdiy/microgame_editor.h, so the scene is a byte pointer here.
 * Members of MicrogameEditor used below: */
#define EDITOR_TILEMAP_9 0x299c      /* tilemaps[9] */

/* Button handler: animates the button and shows message 0x140035 plus the
 * word at data_021cad24 + 0xB54 on tilemap 9, in a prompt with one answer
 * (callback 224, as a member of the scene control). */
extern "C" void PressLessonHintButton(u8 *editor, int button) {
  ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
  int text = GetMessageString(gMessageBank,
                              *(int *)(gSaveManagerHigh + 0xb54) + 0x140035);
  SizePromptToText(editor, editor + EDITOR_TILEMAP_9, text, 640, 1, 11, 12, 20);
  MemberCallbackRecord p = gMicrogameEditorCallbacks[224];
  p.encodedThisAdjustment -= 112;
  ShowPromptSingleA(editor, p, gNoCallback);
}
