/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunTimedSceneAction main_0204b594_usa_RunTimedSceneAction
#define ReadScriptBoolean target_0204c52c
#define DynamicCast target_020b6384
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
extern "C" {
extern u8 target_020c165c[];
}

class SceneActions {
public:
  virtual void action0();
  virtual void action1();
  virtual void action2();
  virtual void action3();
  virtual void action4();
  virtual void action5();
  virtual void action6();
  virtual void action7();
  virtual void action8();
  virtual void action9();
  virtual void action10();
  virtual void action11();
  virtual void action12();
  virtual void action13();
  virtual void action14();
  virtual void action15();
  virtual void action16();
  virtual void action17();
};

extern "C" int RunTimedSceneAction(u8 *script) {
  u8 *command;
  if (!script[0xd5]) {
    script[0xd5] = 1;
    u8 *object = *(u8 **)(script + 8);
    if (object)
      object = DynamicCast(object, target_020c0544, target_020c165c, -1);
    if (object) {
      command = (u8 *)&target_021cc998;
      u8 first = 0, second = 0;
      ReadScriptBoolean(script, &first, command + 4);
      ReadScriptBoolean(script, &second, command + 12);
      typedef void (*Action)(u8 *);
      if (first) {
        if (second)
          ((SceneActions *)object)->action15();
        else
          ((SceneActions *)object)->action17();
      } else {
        if (second)
          ((SceneActions *)object)->action14();
        else
          ((SceneActions *)object)->action16();
      }
    }
    *(int *)(script + 12) = 0;
  }
  if (*(int *)(script + 12) < 0x8000)
    return 0;
  script[0xd5] = 0;
  return 0;
}
