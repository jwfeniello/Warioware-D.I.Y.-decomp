/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdMusic main_0204b594_usa_RunTimedSceneAction
#define ReadScriptBoolean target_0204c52c
#define gTypeInfoIMenuBase target_020c165c
#define gScriptCommand target_021cc998
/* NAMES END */
#include "wwdiy/script_commands.h"

#define MUSIC_WAIT_FRAMES 8

/* The scene's virtual slots up to the four for its music. */
class SceneMusic {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void stopMenuMusic();
  virtual void startMenuMusic();
  virtual void stopMusic();
  virtual void startMusic();
};

/* SCRIPT_OP_MUSIC: starts or stops the music of the scene or of its menu, through
 * the scene's virtual slots 14-17, and waits eight frames. Operands: [start],
 * [menu]. */
extern "C" int ScriptCmdMusic(EventProc *proc) {
  u8 *command;
  if (!proc->waiting) {
    proc->waiting = 1;
    SCENE_AS(SceneMusic, scene, proc, gTypeInfoIMenuBase);
    if (scene) {
      command = (u8 *)&gScriptCommand;
      u8 start = 0, menu = 0;
      ReadScriptBoolean(proc, &start, SCRIPT_OPERAND(command, 0));
      ReadScriptBoolean(proc, &menu, SCRIPT_OPERAND(command, 1));
      if (start) {
        if (menu)
          scene->startMenuMusic();
        else
          scene->startMusic();
      } else {
        if (menu)
          scene->stopMenuMusic();
        else
          scene->stopMusic();
      }
    }
    proc->list.timer = 0;
  }
  if (proc->list.timer < SCRIPT_FRAMES(MUSIC_WAIT_FRAMES))
    return 0;
  proc->waiting = 0;
  return 0;
}
