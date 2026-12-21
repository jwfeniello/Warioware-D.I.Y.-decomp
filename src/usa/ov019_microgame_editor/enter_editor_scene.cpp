typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

/* The application state at data_021cad24; the word at 0xB2C points at the
 * game being edited (CurrentGame). */
struct Scene {
  u8 pad[0xb2c];
  u8 *data;
};
extern "C" {
/* data_021a2b70: probably set when the editor opens for a lesson.
 * gWorkCreation: the game data the editor works on. */
extern u8 target_021a2b70, target_021b5d24[];
extern Scene gSaveManagerHigh;
extern int gEditLock;   /* edit permission (EDIT_SESSION_LESSON) */
void InitMicrogameEditorScene(MicrogameEditor *);
}

/* Scene entry: when data_021a2b70 is set, makes gWorkCreation the game
 * being edited and starts a lesson session (edit permission
 * EDIT_SESSION_LESSON); then runs InitMicrogameEditorScene. */
extern "C" void EnterEditorScene(MicrogameEditor *editor) {
  if (target_021a2b70) {
    gSaveManagerHigh.data = target_021b5d24;
    gEditLock = EDIT_SESSION_LESSON;
  }
  InitMicrogameEditorScene(editor);
}
