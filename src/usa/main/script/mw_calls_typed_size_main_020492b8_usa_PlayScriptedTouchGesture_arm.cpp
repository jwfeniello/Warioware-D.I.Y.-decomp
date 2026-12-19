/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptCmdPlayDrag main_020492b8_usa_PlayScriptedTouchGesture
#define FreeHeapLocked target_0200274c
#define ReadScriptS32 target_0204ce94
#define AllocWithFlags target_02002730
#define LinearInterpolate target_0200c4b8
#define gTouchInput target_020c97d8
#define StartTouchPlayback target_02005ae8
#define StopTouchPlayback target_02005b48
#define MoveHandToNextTouch target_0204d0bc
#define gScriptCommand target_021cc998
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "wwdiy/script_commands.h"

#define WAIT_SAMPLES 30            /* before the pen goes down and after it is lifted */
#define EMPTY_SAMPLES 8
#define PEN_UP 3                   /* TouchPoint.invalid of a sample without a touch */
extern "C" {
void *AllocWithFlags(unsigned size, int clear);
int LinearInterpolate(int t, int t0, int t1, int from, int to);
void StartTouchPlayback(TouchInput *, void *samples, unsigned count, int samplesPerFrame, int dx, int dy);
void StopTouchPlayback(TouchInput *);
void MoveHandToNextTouch(EventProc *);
void FreeHeapLocked(void *);
}

/* SCRIPT_OP_PLAY_DRAG: the same as ScriptCmdPlayTouch with a recording made on the
 * spot: the pen goes down at (x0, y0) after 30 samples, moves to (x1, y1) at
 * about a pixel a sample, and stays off for 29 more. Operands: x0, y0, x1, y1,
 * [drag]; without `drag` it plays seven samples of nothing. */
extern "C" int ScriptCmdPlayDrag(EventProc *proc) {
  if (!proc->waiting) {
    u8 *command = (u8 *)&gScriptCommand;
    proc->waiting = 1;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    u8 drag = 0;
    ReadScriptS32(proc, &x0, SCRIPT_OPERAND(command, 0));
    ReadScriptS32(proc, &y0, SCRIPT_OPERAND(command, 1));
    ReadScriptS32(proc, &x1, SCRIPT_OPERAND(command, 2));
    ReadScriptS32(proc, &y1, SCRIPT_OPERAND(command, 3));
    ReadScriptBoolean(proc, &drag, SCRIPT_OPERAND(command, 4));
    if (drag) {
      TouchPoint *sample;
      int step;
      int length;
      int dx = x1 - x0, dy = y1 - y0;
      if (dx < 0)
        dx = -dx;
      if (dy < 0)
        dy = -dy;
      int lo = (dx <= dy ? dx : dy);
      int hi = (dx >= dy ? dx : dy);
      length = hi + lo / 2;
      int count = length + 2 * WAIT_SAMPLES;
      if (SCRIPT_RECORDING(proc)) {
        FreeHeapLocked(SCRIPT_RECORDING(proc));
        SCRIPT_RECORDING(proc) = 0;
      }
      SCRIPT_RECORDING(proc) =
          AllocWithFlags(count * sizeof(TouchPoint), 0);
      SCRIPT_RECORDING_STEP(proc) = 1;
      SCRIPT_RECORDING_LENGTH(proc) = count;
      sample = (TouchPoint *)SCRIPT_RECORDING(proc);
      for (int i = 0; i < WAIT_SAMPLES; i++) {
        sample->x = x0;
        sample->y = y0;
        sample->down = 0;
        sample->invalid = PEN_UP;
        ++sample;
      }
      for (step = 0; step < length; step++) {
        sample->x = LinearInterpolate(step, 0, length, x0, x1);
        sample->y = LinearInterpolate(step, 0, length, y0, y1);
        sample->down = 1;
        sample->invalid = 0;
        ++sample;
      }
      sample->x = x1;
      sample->y = y1;
      sample->down = 1;
      sample->invalid = 0;
      ++sample;
      for (int i = 1; i < WAIT_SAMPLES; i++) {
        sample->x = x1;
        sample->y = y1;
        sample->down = 0;
        sample->invalid = PEN_UP;
        ++sample;
      }
    } else {
      if (SCRIPT_RECORDING(proc)) {
        FreeHeapLocked(SCRIPT_RECORDING(proc));
        SCRIPT_RECORDING(proc) = 0;
      }
      SCRIPT_RECORDING(proc) = AllocWithFlags(EMPTY_SAMPLES * sizeof(TouchPoint), 0);
      SCRIPT_RECORDING_STEP(proc) = 1;
      SCRIPT_RECORDING_LENGTH(proc) = EMPTY_SAMPLES;
      TouchPoint *sample = (TouchPoint *)SCRIPT_RECORDING(proc);
      for (int i = 1; i < EMPTY_SAMPLES; i++) {
        sample->x = 0;
        sample->y = 0;
        sample->down = 0;
        sample->invalid = PEN_UP;
        ++sample;
      }
    }
    StartTouchPlayback(&gTouchInput, SCRIPT_RECORDING(proc),
                    SCRIPT_RECORDING_LENGTH(proc), SCRIPT_RECORDING_STEP(proc), 0, 0);
    if (EVENT_PROC_BITS(proc)->touchInput)
      MoveHandToNextTouch(proc);
  }
  if (gTouchInput.playing == 1) {
    proc->list.flags21 &= ~LIST_TAKES_TOUCH;
    return 0;
  }
  StopTouchPlayback(&gTouchInput);
  if (SCRIPT_RECORDING(proc)) {
    FreeHeapLocked(SCRIPT_RECORDING(proc));
    SCRIPT_RECORDING(proc) = 0;
  }
  proc->waiting = 0;
  return 0;
}
