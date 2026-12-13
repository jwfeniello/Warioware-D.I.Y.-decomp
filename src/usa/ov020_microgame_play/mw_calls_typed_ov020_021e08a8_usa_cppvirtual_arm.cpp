/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShutdownSceneThread ov020_021e08a8_usa_cppvirtual
#define WakeThreadIfNotDone target_020933e0
#define WakeThreadLocked target_020934dc
#define FreeHeapLocked target_0200274c
#define OS_IsThreadTerminated target_02093410
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* The scene's control (the base class at +0x38); slot 9 is
 * UpdateWidgetAndChildren in ov020's vtable. */
struct SceneControl {
    virtual void method_0();
    virtual void method_1();
    virtual void method_2();
    virtual void method_3();
    virtual void method_4();
    virtual void method_5();
    virtual void method_6();
    virtual void method_7();
    virtual void method_8();
    virtual int method_9(...);
};
extern "C" int FreeHeapLocked(...);
extern "C" int WakeThreadIfNotDone(...);
extern "C" int OS_IsThreadTerminated(...);
extern "C" int WakeThreadLocked(...);

/* Frees `buffer` if it is set and clears it. */
#define FREE_BUFFER(buffer) \
  if ((buffer) != 0) { \
    FreeHeapLocked(buffer); \
    (buffer) = 0; \
  }

/* If the scene's thread has not terminated, calls WakeThreadLocked and
 * WakeThreadIfNotDone on it (probably to end it and wait). Then calls slot 9
 * of the control and frees the scene's ten heap blocks. */
extern "C" void ShutdownSceneThread(MicrogamePlay *play) {
  if (OS_IsThreadTerminated(play->thread) == 0) {
    WakeThreadLocked(play->thread);
    WakeThreadIfNotDone(play->thread);
  }
  ((SceneControl *)play->control)->method_9();
  FREE_BUFFER(play->sprites[0].files[0]);
  FREE_BUFFER(play->sprites[0].files[1]);
  FREE_BUFFER(play->sprites[1].files[0]);
  FREE_BUFFER(play->sprites[1].files[1]);
  FREE_BUFFER(play->sprites[2].files[0]);
  FREE_BUFFER(play->sprites[2].files[1]);
  FREE_BUFFER(play->sprites[3].files[0]);
  FREE_BUFFER(play->sprites[3].files[1]);
  FREE_BUFFER(play->buffer41220);
  FREE_BUFFER(play->buffer41214);
}
