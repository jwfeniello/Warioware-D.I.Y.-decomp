/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartMicrogameRuntime itcm_01ff9d5c_usa_ghidra_virtual
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define RenderAllMicrogameObjects target_01ffdb48
/* NAMES END */
#include "wwdiy/microgame_engine.h"

typedef void DisplayMethod(Display *display);
extern void DecodeMicrogameRulesAndInitializeObjects(MicrogameRuntime *runtime);
extern void RenderAllMicrogameObjects(MicrogameRuntime *runtime);

/* Starts the loaded microgame from the beginning: clears the per-play state
 * and the sound queue, passes the mirroring to the display and restarts it
 * (Display slot 4), decodes the rules into fresh objects and draws them. */
void RestartMicrogameRuntime(MicrogameRuntime *runtime)

{
  int slot;
  int next;

  runtime->wasFrozen = 0;
  runtime->frozen = 0;
  runtime->screenTouched = 0;
  runtime->onceEffectPlayed = 0;
  runtime->time = 0;
  runtime->timeAfterResult = 0;
  runtime->tickRemainder = 0;
  *(int *)runtime->reserved38 = 0;  /* an int that the engine only clears */
  runtime->won = 0;
  runtime->lost = 0;
  runtime->wonThisTick = 0;
  runtime->lostThisTick = 0;
  runtime->beat = -1;
  runtime->firstBeat = -1;
  runtime->sounds.count = 0;
  slot = 0;
  do {
    runtime->sounds.soundIds[slot] = 0;
    next = slot + 1;
    runtime->sounds.x[slot] = 0;
    slot = next;
  } while (next < MICROGAME_SOUND_SLOTS);
  ((DisplayFields *)runtime->display)->flipX = runtime->flipX;
  ((DisplayFields *)runtime->display)->flipY = runtime->flipY;
  ((DisplayMethod **)((DisplayFields *)runtime->display)->vtable)[DISPLAY_SLOT_RESTART](runtime->display);
  DecodeMicrogameRulesAndInitializeObjects(runtime);
  RenderAllMicrogameObjects(runtime);
  return;
}
