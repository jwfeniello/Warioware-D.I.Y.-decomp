/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitJobTitle ov015_021e04d8_usa_CommitEditedSceneText
#define GetKeyboardResult target_0203b55c
#define SetAnimationActive target_0200ee2c
#define gSaveManagerHigh target_021cad24
#define DrawJobTitle target_021e0d18
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/job_editor.h"
#include "wwdiy/save.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern MemberCallbackRecord gJobEditorCallbacks[];
void GetKeyboardResult(JobTitleEditor *, u8 *, int), DrawJobTitle(JobEditor *),
    RestartControlAnimation(JobTitleEditor *, int), SetAnimationActive(SceneSprite *, int),
    PlaySoundEffect(u8 *, int);
}

/* JOB_CB_COMMIT_TITLE, the title editor's confirm: writes the entered text
 * into a local buffer (not used afterwards) and into the game's title,
 * draws the title, closes the editor (JOB_CB_TITLE_CLOSED runs once it is
 * closed), stops two of its buttons and plays a sound. */
extern "C" void CommitJobTitle(JobEditor *editor) {
  u8 text[JOB_TITLE_BUFFER];
  GetKeyboardResult(&editor->titleEditor, text, 0);
  u8 *game = (u8 *)gSaveManagerHigh.writeRecord;
  game[JOB_TITLE_END] = 0;
  GetKeyboardResult(&editor->titleEditor, game + JOB_TITLE, 0);
  DrawJobTitle(editor);
  RestartControlAnimation(&editor->titleEditor, 8);
  MemberCallbackRecord done = gJobEditorCallbacks[JOB_CB_TITLE_CLOSED];
  done.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
  *(MemberCallbackRecord *)&editor->titleEditor.done = done;
  SetAnimationActive(&editor->titleEditor.buttons[1], 0);
  SetAnimationActive(&editor->titleEditor.buttons[2], 0);
  /* Bit 0 of byte 0x2C of the scene base's first widget (0xCB0, unnamed in
   * scene.h); addressed from the scene, as widgets[0] compiles to other
   * address arithmetic. */
  ((u8 *)editor)[0xcb0] &= ~1;
  PlaySoundEffect(editor->sound, JOB_SOUND_TITLE_DONE);
}
