/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AskEditorAddAction ov019_02202ad0_usa_ConfigureSelectionPrompt
#define gMicrogameEditorCallbacks target_0220b5e0
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SizePromptToText target_020388fc
#define ShowPromptChoice2 target_02038290
#define ShowRuleTextPage target_02203818
#define JumpObjectMotionToEnd target_0200e360
#define SetEditorPanelInputDisabled target_021e31d0
/* NAMES END */
typedef unsigned char u8;
#include "generated/member_callback.h"
#include "wwdiy/microgame_editor.h"
extern "C" {
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
extern MemberCallbackRecord gNoCallback;    /* the empty callback */
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SizePromptToText(MicrogameEditor *, u8 *tilemap, int text, int, int, int, int, int),
    ShowPromptChoice2(MicrogameEditor *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord);
void ShowRuleTextPage(MicrogameEditor *), JumpObjectMotionToEnd(EditorControl *),
    SetEditorPanelInputDisabled(MicrogameEditor *, int);
}
/* Callback `index` of the editor's table, made a member of the scene
 * control at 0x38 (this adjustment stored doubled: 112 = 2 x 0x38). */
static inline MemberCallbackRecord panelCallback(int index) {
  MemberCallbackRecord p = gMicrogameEditorCallbacks[index];
  p.encodedThisAdjustment -= 112;
  return p;
}

#define TOOLBAR(i) controls2AC8[i]
#define SELECTION_PROMPT 0x140055

/* Opens a prompt with message 0x140055 on tilemaps[11]: places the list,
 * takes CONTROL_ENABLED from toolbar [3] and [15]-[18], finishes [15]'s
 * animation, clears the scene control's CONTROL_BUSY, disables the
 * panel's input and sets the prompt's callbacks (63, 62, none, 139,
 * 60). */
extern "C" void AskEditorAddAction(MicrogameEditor *editor) {
  ShowRuleTextPage(editor);
  editor->TOOLBAR(3).inputFlags &= ~CONTROL_ENABLED;
  editor->TOOLBAR(15).inputFlags &= ~CONTROL_ENABLED;
  editor->TOOLBAR(16).inputFlags &= ~CONTROL_ENABLED;
  editor->TOOLBAR(17).inputFlags &= ~CONTROL_ENABLED;
  editor->TOOLBAR(18).inputFlags &= ~CONTROL_ENABLED;
  JumpObjectMotionToEnd(&editor->TOOLBAR(15));
  editor->control.flags &= ~CONTROL_BUSY;
  SetEditorPanelInputDisabled(editor, 1);
  SizePromptToText(editor, editor->tilemaps[11],
                  GetMessageString(gMessageBank, SELECTION_PROMPT), 640, 0, 11, 12,
                  20);
  ShowPromptChoice2(editor, 0, panelCallback(63), panelCallback(62),
                  gNoCallback, panelCallback(139), panelCallback(60));
}
