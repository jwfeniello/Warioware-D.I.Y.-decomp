/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenJobTitleEditor ov015_021e0ec0_usa_OpenSceneTextEditor
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gJobEditorFolder target_021e3ac4
#define str_GTBNameG_NSCR target_021e3b90
#define GetMessageString target_0200c3cc
#define PickRandomMessageFromBank29 target_0203a4c8
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define SetKeyboardText target_0203b350
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define DrawPromptTextLayer target_02038ca0
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "generated/member_callback.h"
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gMessageBank[];
/* File names. */
extern u8 gJobEditorFolder[], str_GTBNameG_NSCR[];
extern MemberCallbackRecord gJobEditorCallbacks[];
int GetMessageString(u8 *bank, int message);
void PickRandomMessageFromBank29(), ResetKeyboardResult(JobTitleEditor *),
    LoadKeyboard(JobTitleEditor *, int, int, int, int), ShowKeyboardRandomButton(JobTitleEditor *, int),
    SetKeyboardText(JobTitleEditor *, u8 *), SetControlVisibility(void *, int),
    JumpObjectMotionToForwardEnd(SceneSprite *), SetMotionReverse(SceneSprite *, int), SetRomDirectory(u8 *),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), DrawPromptTextLayer(JobEditor *, CanvasSurface *, int);
}

/* JOB_CB_EDIT_TITLE, run from the paint button on the title tab: unlocks
 * the scene's control, opens the title editor on the game's title with its
 * keyboard, confirm (JOB_CB_COMMIT_TITLE) and cancel (JOB_CB_CANCEL_TITLE),
 * shows its three buttons, loads the editor's background into main BG0,
 * hides the tabs, menu, title tab and part buttons and shows "Name the
 * game.". */
extern "C" void OpenJobTitleEditor(JobEditor *editor) {
  editor->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  ResetKeyboardResult(&editor->titleEditor);
  LoadKeyboard(&editor->titleEditor, 880, 12, 104, 52);
  ShowKeyboardRandomButton(&editor->titleEditor, 1);
  editor->titleEditor.pickHint = PickRandomMessageFromBank29;
  u8 *game = (u8 *)gSaveManagerHigh.writeRecord;
  game[JOB_TITLE_END] = 0;
  SetKeyboardText(&editor->titleEditor, game + JOB_TITLE);
  SetControlVisibility(&editor->titleEditor, 1);
  MemberCallbackRecord onConfirm = gJobEditorCallbacks[JOB_CB_COMMIT_TITLE];
  onConfirm.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&editor->titleEditor.onConfirm = onConfirm;
  MemberCallbackRecord onCancel = gJobEditorCallbacks[JOB_CB_CANCEL_TITLE];
  onCancel.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&editor->titleEditor.onCancel = onCancel;
  JumpObjectMotionToForwardEnd(&editor->titleEditor.buttons[0]);
  JumpObjectMotionToForwardEnd(&editor->titleEditor.buttons[1]);
  JumpObjectMotionToForwardEnd(&editor->titleEditor.buttons[2]);
  SetMotionReverse(&editor->titleEditor.buttons[0], 1);
  SetMotionReverse(&editor->titleEditor.buttons[1], 1);
  SetMotionReverse(&editor->titleEditor.buttons[2], 1);
  SetRomDirectory(gJobEditorFolder);
  LoadScreenTilemap(gBgLayers, str_GTBNameG_NSCR, 0, 0);
  SetControlVisibility(&editor->tabGroup, 0);
  SetControlVisibility(&editor->menuList, 0);
  SetControlVisibility(&editor->titleTabList, 0);
  SetControlVisibility(&editor->partButtonList, 0);
  DrawPromptTextLayer(editor, &editor->messageBackground, GetMessageString(gMessageBank, JOB_MSG_NAME_GAME));
}
