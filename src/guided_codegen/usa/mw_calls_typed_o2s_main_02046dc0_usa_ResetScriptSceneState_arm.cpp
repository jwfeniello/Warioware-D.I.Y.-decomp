/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetScriptSceneState main_02046dc0_usa_ResetScriptSceneState
#define gTouchInput target_020c97d8
#define FreeHeapLocked target_0200274c
#define ClearField814 target_02005b48
#define SetScriptSceneSelectedObject target_0204f410
#define StopTutorialScript target_02034e08
#define ResetScriptSceneSlots target_0204d1ec
#define DynamicCast target_020b6384
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct Receiver;
typedef void (Receiver::*ScriptCallback)(u8 *);
struct StateFlags {
  u8 first : 1, second : 1, rest : 6;
};
extern "C" {
extern u8 target_020c2810[], gTouchInput[];
void FreeHeapLocked(void *), ClearField814(u8 *), SetScriptSceneSelectedObject(u8 *, int),
    StopTutorialScript(u8 *);
int ResetScriptSceneSlots(u8 *);
}

extern "C" void ResetScriptSceneState(u8 *script) {
  {
    int i = 0;
    if (i < 5) {
      do {
        if ((*(u8 **)(script + i * 8 + 0x128))) {
          (*(u8 **)(script + i * 8 + 0x128))[0x20] &= ~128;
          (*(u8 **)(script + i * 8 + 0x128)) = 0;
        }
        (script + i * 8)[0x12c] = 0;
        ((StateFlags *)(script + 0x12d + i * 8))->first = 0;
        i++;
      } while (i < 5);
    }
  }
  script[0xd6] = 255;
  ((StateFlags *)(script + 0xe4))->first = 0;
  ((StateFlags *)(script + 0xe4))->second = 0;
  if (*(void **)(script + 0x308)) {
    FreeHeapLocked(*(void **)(script + 0x308));
    *(void **)(script + 0x308) = 0;
  }
  ClearField814(gTouchInput);
  gTouchInput[0x812] = 0;
  u8 *scene = *(u8 **)(script + 8);
  if (scene)
    scene = DynamicCast(scene, target_020c0544, target_020c2810, -1);
  if (scene)
    SetScriptSceneSelectedObject(scene, ResetScriptSceneSlots(script));
  StopTutorialScript(target_021cc990);
  if (*(Receiver **)(script + 0x58) && *(ScriptCallback *)(script + 0xb4))
    ((*(Receiver **)(script + 0x58))->*(*(ScriptCallback *)(script + 0xb4)))(
        script);
  script[0xd5] = 1;
  *(unsigned short *)(script + 0xda) = 0;
  ((StateFlags *)(script + 0x21))->first = 0;
}
