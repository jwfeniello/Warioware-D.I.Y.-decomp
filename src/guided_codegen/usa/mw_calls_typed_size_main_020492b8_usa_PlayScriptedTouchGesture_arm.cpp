#include "src/guided_codegen/usa/script_command.h"
struct InputSample {
  short x, y, down, flags;
};
extern "C" {
extern u8 target_020c97d8[];
InputSample *target_02002730(int, int);
void target_0200274c(void *),
    target_02005ae8(u8 *, void *, unsigned, int, int, int),
    target_0204d0bc(u8 *), target_02005b48(u8 *);
int target_0200c4b8(int, int, int, int, int);
}
extern "C" int main_020492b8_usa_PlayScriptedTouchGesture(u8 *script) {
  if (!script[0xd5]) {
    u8 *command = (u8 *)&target_021cc998;
    script[0xd5] = 1;
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    u8 drag = 0;
    target_0204ce94(script, &x0, command + 4);
    target_0204ce94(script, &y0, command + 12);
    target_0204ce94(script, &x1, command + 20);
    target_0204ce94(script, &y1, command + 28);
    target_0204c52c(script, &drag, command + 36);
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
        target_0200274c(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(InputSample **)(script + 0x308) =
          target_02002730(count * sizeof(InputSample), 0);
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
        sample->x = target_0200c4b8(step, 0, length, x0, x1);
        sample->y = target_0200c4b8(step, 0, length, y0, y1);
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
        target_0200274c(*(u8 **)(script + 0x308));
        *(u8 **)(script + 0x308) = 0;
      }
      *(InputSample **)(script + 0x308) = target_02002730(64, 0);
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
    target_02005ae8(target_020c97d8, *(u8 **)(script + 0x308),
                    *(unsigned *)(script + 0xe0), script[0xdc], 0, 0);
    if (((unsigned)script[0xe4] << 30) >> 31)
      target_0204d0bc(script);
  }
  if (*(int *)(target_020c97d8 + 0x814) == 1) {
    script[0x21] &= ~1;
    return 0;
  }
  target_02005b48(target_020c97d8);
  if (*(u8 **)(script + 0x308)) {
    target_0200274c(*(u8 **)(script + 0x308));
    *(u8 **)(script + 0x308) = 0;
  }
  script[0xd5] = 0;
  return 0;
}
