/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdChangeScene main_0204c908_usa_selection_callback
#define ReadScriptU8 target_0204c6d4
#define PrepareSceneForScript target_0204c030
#define gScriptCommand target_021cc998
/* NAMES END */
#include "wwdiy/event_script.h"
#include "wwdiy/scene_manager.h"
typedef unsigned char u8;

struct Receiver {};
typedef void (Receiver::*Callback)(void *);
extern "C" {
extern EventScriptCommand gScriptCommand;
void ReadScriptU8(EventProc *, u8 *, const EventScriptOperand *);
void PrepareSceneForScript(EventProc *, int mode, int option, int value, int extra);
}
#define OPERAND(command, i) ((EventScriptOperand *)((command) + 4 + (i) * 8))
#define SCENE_MODES (SCENE_MODE_STAFF_ROLL + 1)
/* A SceneCallback field as the member function pointer it is. */
#define CALLBACK(field) (*(Callback *)&(field))

/* SCRIPT_OP_REPLACE_SCENE and SCRIPT_OP_REQUEST_SCENE: goes to another screen,
 * instead of this one or on top of it, through the scene's callback for that
 * (EventProc.callback2E8 and 2F0; they read the mode from the processor's id
 * byte at 0xBC), and sets up what that screen starts with. Operands: enum
 * SceneMode, three numbers for PrepareSceneForScript. */
extern "C" int ScriptCmdChangeScene(EventProc *proc) {
  /* As bytes: through the struct the compiler loads each operand's address
   * as a constant of its own. */
  u8 *command = (u8 *)&gScriptCommand;
  u8 mode = 0, option = 0, value = 0, extra = 0;

  ReadScriptU8(proc, &mode, OPERAND(command, 0));
  ReadScriptU8(proc, &option, OPERAND(command, 1));
  ReadScriptU8(proc, &value, OPERAND(command, 2));
  ReadScriptU8(proc, &extra, OPERAND(command, 3));
  if (mode < SCENE_MODES) {
    ((u8 *)proc)[0xBC] = mode;
    Receiver *scene = *(Receiver **)((u8 *)proc + 0x58);
    if (scene) {
      switch (((EventScriptCommand *)command)->operation) {
      case SCRIPT_OP_REPLACE_SCENE:
        if (CALLBACK(proc->callback2E8))
          (scene->*CALLBACK(proc->callback2E8))(proc);
        break;
      case SCRIPT_OP_REQUEST_SCENE:
        if (CALLBACK(proc->callback2F0))
          (scene->*CALLBACK(proc->callback2F0))(proc);
        break;
      }
    }
    PrepareSceneForScript(proc, mode, option, value, extra);
  }
  return 0;
}
