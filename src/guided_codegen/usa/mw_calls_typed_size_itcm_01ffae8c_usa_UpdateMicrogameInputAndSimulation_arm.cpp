/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMicrogameInputAndSimulation itcm_01ffae8c_usa_UpdateMicrogameInputAndSimulation
/* NAMES END */
#include "wwdiy/microgame_engine.h"

#define _s32_div_f target_020b3f68
#define IsMicrogameTimeUp target_01ffd2b8
#define CountActiveMicrogameObjects target_020313b4
#define GetMicrogameObjectSlotOrder target_02031618
#define TestObjectPixelAtPoint target_01ff9700
#define AdvanceMicrogameSimulation target_01ffb108
extern "C" {
int _s32_div_f(int, int), IsMicrogameTimeUp(MicrogameRuntime *),
    CountActiveMicrogameObjects(u8 *game),
    GetMicrogameObjectSlotOrder(u8 *game, int i),
    TestObjectPixelAtPoint(MicrogameObject *, u8 *game, int x, int y);
void AdvanceMicrogameSimulation(MicrogameRuntime *, int elapsed);
}

#define PLAY_WIDTH MICROGAME_PLAY_WIDTH
#define PLAY_HEIGHT MICROGAME_PLAY_HEIGHT

// One frame of a running microgame: convert the tempo to elapsed ticks, find
// the object under the stylus, advance the simulation, and play the sounds
// that actions queued. The play area is 192 x 128 and may be mirrored. Once
// time is up only the clock moves on (and the display's tick).
extern "C" void UpdateMicrogameInputAndSimulation(MicrogameRuntime *s) {
  if (s->paused)
    return;
  // Each frame advances tempo / 120 ticks (20.12 fixed point).
  int dt = _s32_div_f(s->tempo << 12, MICROGAME_TEMPO_BASE);
  if (s->won || s->lost)
    s->timeAfterResult += dt;
  if (IsMicrogameTimeUp(s)) {
    s->time += dt;
    s->display->tick(MICROGAME_TICK);
    return;
  }
  if (s->display->touched()) {
    // Tap the topmost object whose pixels are under the stylus.
    for (int i = 0; i < CountActiveMicrogameObjects(s->game); ++i) {
      int object = GetMicrogameObjectSlotOrder(s->game, i);
      MicrogameObject *state = &s->objects[object];
      if (!state->active)
        continue;
      int y = s->display->touchY();
      if (s->flipY)
        y = PLAY_HEIGHT - y;
      int x = s->display->touchX();
      if (s->flipX)
        x = PLAY_WIDTH - x;
      if (TestObjectPixelAtPoint(state, s->game, x, y)) {
        state->tapped = 1;
        break;
      }
    }
    if (s->display->touchX() >= 0 && s->display->touchX() < PLAY_WIDTH &&
        s->display->touchY() >= 0 && s->display->touchY() < PLAY_HEIGHT)
      s->screenTouched = 1;
  }
  AdvanceMicrogameSimulation(s, dt);
  // Play the queued sounds, oldest first once the queue has wrapped.
  if (s->sounds.count < MICROGAME_SOUND_SLOTS) {
    for (int i = 0; i < s->sounds.count; ++i) {
      int x;
      if (s->flipX)
        x = PLAY_WIDTH - s->sounds.x[i];
      else
        x = s->sounds.x[i];
      int sound = s->sounds.soundIds[i];
      s->display->playSound(sound, x);
    }
  } else {
    for (int j = 0; j < MICROGAME_SOUND_SLOTS; ++j) {
      int i = (j + s->sounds.count) % MICROGAME_SOUND_SLOTS;
      int x;
      if (s->flipX)
        x = PLAY_WIDTH - s->sounds.x[i];
      else
        x = s->sounds.x[i];
      int sound = s->sounds.soundIds[i];
      s->display->playSound(sound, x);
    }
  }
  s->sounds.count = 0;
}
