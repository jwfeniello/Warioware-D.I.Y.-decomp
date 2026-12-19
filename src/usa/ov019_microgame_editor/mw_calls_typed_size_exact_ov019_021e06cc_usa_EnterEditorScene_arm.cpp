/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterEditorScene ov019_021e06cc_usa_EnterEditorScene
#define InitMicrogameEditorScene target_021e078c
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
/* NAMES END */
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
 * data_021b5d24: the game data the editor works on. */
extern u8 target_021a2b70, target_021b5d24[];
extern Scene gSaveManagerHigh;
extern int gEditLock;   /* edit permission (EDIT_SESSION_LESSON) */
void InitMicrogameEditorScene(MicrogameEditor *);
}

/* Scene entry: when data_021a2b70 is set, makes data_021b5d24 the game
 * being edited and starts a lesson session (edit permission
 * EDIT_SESSION_LESSON); then runs InitMicrogameEditorScene. */
extern "C" void EnterEditorScene(MicrogameEditor *editor) {
  if (target_021a2b70) {
    gSaveManagerHigh.data = target_021b5d24;
    gEditLock = EDIT_SESSION_LESSON;
  }
  InitMicrogameEditorScene(editor);
}
