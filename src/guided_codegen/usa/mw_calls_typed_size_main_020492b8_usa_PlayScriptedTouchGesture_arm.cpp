/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayScriptedTouchGesture main_020492b8_usa_PlayScriptedTouchGesture
#define gTouchInput target_020c97d8
#define FreeHeapLocked target_0200274c
#define ResolveScriptVariableOperandS32 target_0204ce94
#define AllocWithFlags target_02002730
#define LinearInterpolate target_0200c4b8
#define StartTouchPlayback target_02005ae8
#define ReadScriptedTouchPosition target_0204d0bc
#define ClearField814 target_02005b48
#define ReadScriptBoolean target_0204c52c
/* NAMES END */
#include "src/guided_codegen/usa/script_command.h"
struct InputSample {
  short x, y, down, flags;
};
extern "C" {
extern u8 gTouchInput[];
InputSample *AllocWithFlags(int, int);
void FreeHeapLocked(void *),
    StartTouchPlayback(u8 *, void *, unsigned, int, int, int),
    ReadScriptedTouchPosition(u8 *), ClearField814(u8 *);
int LinearInterpolate(int, int, int, int, int);
}
extern "C" int PlayScriptedTouchGesture(u8 *script) {
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    script[0xd5] = 1;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    u8 drag = 0;
    ResolveScriptVariableOperandS32(script, &x0, command + 4);
    ResolveScriptVariableOperandS32(script, &y0, command + 12);
    ResolveScriptVariableOperandS32(script, &x1, command + 20);
    ResolveScriptVariableOperandS32(script, &y1, command + 28);
    ReadScriptBoolean(script, &drag, command + 36);
    if (drag) {
      InputSample *sample;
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
      int count = length + 60;
      if (*(u8 **)(script + 0x308)) {
        FreeHeapLocked(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(InputSample **)(script + 0x308) =
          AllocWithFlags(count * sizeof(InputSample), 0);
      script[0xdc] = 1;
      *(int *)(script + 0xe0) = count;
      sample = *(InputSample **)(script + 0x308);
      for (int i = 0; i < 30; i++) {
        sample->x = x0;
        sample->y = y0;
        sample->down = 0;
        sample->flags = 3;
        ++sample;
      }
      for (step = 0; step < length; step++) {
        sample->x = LinearInterpolate(step, 0, length, x0, x1);
        sample->y = LinearInterpolate(step, 0, length, y0, y1);
        sample->down = 1;
        sample->flags = 0;
        ++sample;
      }
      sample->x = x1;
      sample->y = y1;
      sample->down = 1;
      sample->flags = 0;
      ++sample;
      for (int i = 1; i < 30; i++) {
        sample->x = x1;
        sample->y = y1;
        sample->down = 0;
        sample->flags = 3;
        ++sample;
      }
    } else {
      if (*(u8 **)(script + 0x308)) {
        FreeHeapLocked(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(InputSample **)(script + 0x308) = AllocWithFlags(64, 0);
      script[0xdc] = 1;
      *(int *)(script + 0xe0) = 8;
      InputSample *sample = *(InputSample **)(script + 0x308);
      for (int i = 1; i < 8; i++) {
        sample->x = 0;
        sample->y = 0;
        sample->down = 0;
        sample->flags = 3;
        ++sample;
      }
    }
    StartTouchPlayback(gTouchInput, *(u8 **)(script + 0x308),
                    *(unsigned *)(script + 0xe0), script[0xdc], 0, 0);
    if (((unsigned)script[0xe4] << 30) >> 31)
      ReadScriptedTouchPosition(script);
  }
  if (*(int *)(gTouchInput + 0x814) == 1) {
    script[0x21] &= ~1;
    return 0;
  }
  ClearField814(gTouchInput);
  if (*(u8 **)(script + 0x308)) {
    FreeHeapLocked(*(u8 **)(script + 0x308));
    *(u8 **)(script + 0x308) = 0;
  }
  script[0xd5] = 0;
  return 0;
}
