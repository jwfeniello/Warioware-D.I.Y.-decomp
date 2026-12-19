/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EndTutorialScript main_02046dc0_usa_ResetScriptSceneState
#define gTypeInfoCEvent target_020c2810
#define gTouchInput target_020c97d8
#define GetNextLessonFile target_0204d1ec
#define FreeHeapLocked target_0200274c
#define StopTouchPlayback target_02005b48
#define SetEventNextLesson target_0204f410
#define StopTutorialScript target_02034e08
#define __dynamic_cast target_020b6384
#define gTypeInfoCDisplayObject target_020c0544
#define gTutorialScript target_021cc990
/* NAMES END */
#include "generated/script_command.h"
#include "wwdiy/menu_ui.h"
struct Receiver;
typedef void (Receiver::*ScriptCallback)(EventProc *);
/* Bit 0 of a byte (EventProcSlot.flags, EventProcBits, flags21). */
struct StateFlags {
  u8 first : 1, second : 1, rest : 6;
};
extern "C" {
/* The RTTI of the scene class the processor's parent is cast to. */
extern u8 gTypeInfoCEvent[], gTouchInput[];
void FreeHeapLocked(void *), StopTouchPlayback(u8 *), SetEventNextLesson(u8 *, int),
    StopTutorialScript(u8 *);
int GetNextLessonFile(EventProc *);
}

/* Ends the tutorial script: releases (unlocks) the controls in the slots,
 * clears the selection and the flags, frees the heap block, clears the
 * touch state, gives the scene (the parent, if it is of the class
 * gTypeInfoCEvent) the selection GetNextLessonFile returns, stops the
 * interpreter (data_021cc990), calls `done` on the receiver and leaves
 * the processor waiting. */
extern "C" void EndTutorialScript(EventProc *proc) {
  /* A guarded do-while: a for loop compiles differently. */
  {
    int i = 0;
    if (i < EVENT_PROC_SLOTS) {
      do {
        if (proc->slots[i].control) {
          proc->slots[i].control->flags &= ~SCENE_CONTROL_LOCKED;
          proc->slots[i].control = 0;
        }
        proc->slots[i].unknown4 = 0;
        ((StateFlags *)&proc->slots[i].flags)->first = 0;
        i++;
      } while (i < EVENT_PROC_SLOTS);
    }
  }
  proc->unknownD6 = EVENT_PROC_NO_SELECTION;
  ((StateFlags *)&proc->flags)->first = 0;
  ((StateFlags *)&proc->flags)->second = 0;
  if (proc->heap308) {
    FreeHeapLocked(proc->heap308);
    proc->heap308 = 0;
  }
  StopTouchPlayback(gTouchInput);
  gTouchInput[0x812] = 0;
  u8 *scene = (u8 *)proc->list.parent;
  if (scene)
    scene = __dynamic_cast(scene, gTypeInfoCDisplayObject, gTypeInfoCEvent, -1);
  if (scene)
    SetEventNextLesson(scene, GetNextLessonFile(proc));
  StopTutorialScript(gTutorialScript);
  if (*(Receiver **)&proc->list.receiver && *(ScriptCallback *)&proc->list.done)
    ((*(Receiver **)&proc->list.receiver)->*(*(ScriptCallback *)&proc->list.done))(
        proc);
  proc->waiting = 1;
  proc->delayFrames = 0;
  ((StateFlags *)&proc->list.flags21)->first = 0;
}
