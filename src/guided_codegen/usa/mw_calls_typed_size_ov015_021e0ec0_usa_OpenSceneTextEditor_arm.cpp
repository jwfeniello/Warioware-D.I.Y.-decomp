/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenJobTitleEditor ov015_021e0ec0_usa_OpenSceneTextEditor
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define PickRandomMessageFromBank29 target_0203a4c8
#define ResetKeyboardResult target_0203b330
#define LoadKeyboard target_0203ac8c
#define ShowKeyboardRandomButton target_0203cd4c
#define SetKeyboardText target_0203b350
#define LoadTwoResources target_0200136c
#define LoadScreenTilemap target_02009380
#define DrawEditorPromptBackground target_02038ca0
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern u8 gMessageBank[];
/* File names. */
extern u8 target_021e3ac4[], target_021e3b90[];
extern MemberCallbackRecord gJobEditorCallbacks[];
int GetMessageString(u8 *bank, int message);
void PickRandomMessageFromBank29(), ResetKeyboardResult(JobTitleEditor *),
    LoadKeyboard(JobTitleEditor *, int, int, int, int), ShowKeyboardRandomButton(JobTitleEditor *, int),
    SetKeyboardText(JobTitleEditor *, u8 *), SetControlVisibility(void *, int),
    CloseControlIfOpen(SceneSprite *), SetAnimationActive(SceneSprite *, int), LoadTwoResources(u8 *),
    LoadScreenTilemap(BgLayer *, u8 *, int, int), DrawEditorPromptBackground(JobEditor *, CanvasSurface *, int);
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
  CloseControlIfOpen(&editor->titleEditor.buttons[0]);
  CloseControlIfOpen(&editor->titleEditor.buttons[1]);
  CloseControlIfOpen(&editor->titleEditor.buttons[2]);
  SetAnimationActive(&editor->titleEditor.buttons[0], 1);
  SetAnimationActive(&editor->titleEditor.buttons[1], 1);
  SetAnimationActive(&editor->titleEditor.buttons[2], 1);
  LoadTwoResources(target_021e3ac4);
  LoadScreenTilemap(gBgLayers, target_021e3b90, 0, 0);
  SetControlVisibility(&editor->tabGroup, 0);
  SetControlVisibility(&editor->menuList, 0);
  SetControlVisibility(&editor->titleTabList, 0);
  SetControlVisibility(&editor->partButtonList, 0);
  DrawEditorPromptBackground(editor, &editor->messageBackground, GetMessageString(gMessageBank, JOB_MSG_NAME_GAME));
}
