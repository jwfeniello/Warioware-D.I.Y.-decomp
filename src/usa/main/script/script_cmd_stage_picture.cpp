#include "wwdiy/script_commands.h"

extern "C" void ShowEventPicture(EventScene *scene, int subScreen, int picture, int palette);

/* SCRIPT_OP_STAGE_PICTURE: changes the backdrop of the tutorial stage
 * (ShowEventPicture). Operands: [sub screen], picture, palette. */
extern "C" int ScriptCmdStagePicture(EventProc *proc) {
  u8 *command;
  SCENE_AS(EventScene, stage, proc, gTypeInfoCEvent);
  if (stage) {
    command = (u8 *)&gScriptCommand;
    u8 subScreen = 1, picture = 0, palette = 0;
    ReadScriptBoolean(proc, &subScreen, SCRIPT_OPERAND(command, 0));
    ReadScriptU8(proc, &picture, SCRIPT_OPERAND(command, 1));
    ReadScriptU8(proc, &palette, SCRIPT_OPERAND(command, 2));
    ShowEventPicture(stage, subScreen, picture, palette);
  }
  return 1;
}
