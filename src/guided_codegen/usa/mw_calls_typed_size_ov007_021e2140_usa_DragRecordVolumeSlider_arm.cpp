/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragRecordVolumeSlider ov007_021e2140_usa_DragRecordVolumeSlider
#define gTouchInput target_020c97d8
#define GetTouchPosition target_020059b4
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/record_player.h"
typedef unsigned char u8;
extern "C" {
extern u8 gTouchInput[];
unsigned short *GetTouchPosition(void *);
void PlaySoundEffect(void *, int);
}

/* Called every frame while the volume knob is held: moves the knob with the
 * stylus between RECORD_VOLUME_LEFT and RECORD_VOLUME_RIGHT, sets the volume
 * (0-0x1000) from its place, and ticks when the volume crosses one of 16
 * marks. */
extern "C" void DragRecordVolumeSlider(RecordPlayer *player, RecordSprite *knob) {
  int x = player->volumeKnobX + (*GetTouchPosition(gTouchInput) - player->touchX);
  if (x > RECORD_VOLUME_RIGHT)
    x = RECORD_VOLUME_RIGHT;
  if (x < RECORD_VOLUME_LEFT)
    x = RECORD_VOLUME_LEFT;
  knob->x = x;
  int prev = player->volume;
  player->volume = ((x - RECORD_VOLUME_LEFT) << 12) / (RECORD_VOLUME_RIGHT - RECORD_VOLUME_LEFT);
  if (x >= RECORD_VOLUME_RIGHT)
    player->volume = 4096;
  if (x <= RECORD_VOLUME_LEFT)
    player->volume = 0;
  for (int i = 0; i < 16; i++) {
    int threshold = (i << 12) / 16;
    if ((prev < threshold && player->volume >= threshold) ||
        (prev >= threshold && player->volume < threshold)) {
      PlaySoundEffect(player->sound, RECORD_SOUND_KNOB_TICK);
      return;
    }
  }
}
