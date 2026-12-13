/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ZoomCommandText ov020_021e3014_usa_UpdateSceneSpriteScale
#define SetControlVisibility target_0200ea20
#define UpdateSpriteImageMatrix target_0200a90c
#define LinearInterpolate target_0200c4b8
/* NAMES END */
#include "wwdiy/microgame_play.h"
extern "C" {
void SetControlVisibility(PlayWidget *, int), UpdateSpriteImageMatrix(unsigned char *);
int LinearInterpolate(int, int, int, int, int);
}

/* The command text starts at twice its size. */
#define COMMAND_ZOOM_START_SCALE 0x2000

/* Step PLAY_STEP_COMMAND_ZOOM, the command text's per-frame callback: the
 * text is shown from PLAY_COMMAND_ZOOM_TICKS to PLAY_COMMAND_HIDE_TICKS of
 * the round and hidden outside them. Until the microgame starts
 * (PLAY_INTRO_TICKS) its scale shrinks linearly from twice to full size;
 * after that it stays at full size. A mirrored microgame (runtime flipX /
 * flipY) mirrors the text too. */
extern "C" void ZoomCommandText(MicrogamePlay *play) {
  int time = play->time;
  if (time < PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK || time > PLAY_COMMAND_HIDE_TICKS * PLAY_TICK) {
    SetControlVisibility(&play->commandText, 0);
    return;
  }
  if (time < PLAY_INTRO_TICKS * PLAY_TICK) {
    int scale = LinearInterpolate(time, PLAY_COMMAND_ZOOM_TICKS * PLAY_TICK,
                                  PLAY_INTRO_TICKS * PLAY_TICK, COMMAND_ZOOM_START_SCALE,
                                  PLAY_SPRITE_FULL_SCALE);
    SetControlVisibility(&play->commandText, 1);
    play->commandText.scaleX = play->runtime.flipX ? -scale : scale;
    play->commandText.scaleY = play->runtime.flipY ? -scale : scale;
    UpdateSpriteImageMatrix(play->commandText.image);
  } else {
    int scale = PLAY_SPRITE_FULL_SCALE;
    play->commandText.scaleX = play->runtime.flipX ? -scale : scale;
    play->commandText.scaleY = play->runtime.flipY ? -scale : scale;
    UpdateSpriteImageMatrix(play->commandText.image);
  }
}
