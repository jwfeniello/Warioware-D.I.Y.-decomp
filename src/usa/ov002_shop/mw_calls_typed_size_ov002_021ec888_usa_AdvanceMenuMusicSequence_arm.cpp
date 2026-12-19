/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePreviewMusic ov002_021ec888_usa_AdvanceMenuMusicSequence
#define SeekTempoTiming target_02034728
#define PlayPreviewNote target_021eca48
#define PlayPreviewDrum target_021ecb58
#define gSaveManager target_021a2d24
#define IsCreationHeaderValid target_0202da58
#define InitTempoTiming target_020346e8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
#include "wwdiy/music.h"

extern "C" {
/* data_0219f010: a main-binary global of unknown layout; byte 0xD0 gates
 * the preview music (probably sound output enabled). */
extern u8 target_0219f010[];
extern u8 gSaveManager[], gShopRecordSong[], gShopGameSong[];
extern int gShopKind;
int IsCreationHeaderValid(u8 *);
void InitTempoTiming(ShopMusicTiming *, int), SeekTempoTiming(ShopMusicTiming *, int),
    PlayPreviewNote(ShopScene *, u8 *, u8 *, int, int, int),
    PlayPreviewDrum(ShopScene *, u8 *, u8 *, int, int);
}

/* The frame time kept by the scene's virtual base: the vtable's word -3 is
 * the offset of the virtual base, whose word at +28 is passed to
 * SeekTempoTiming. */
#define FRAME_TIME(scene) (*(int *)((u8 *)(scene) + (*(int **)(scene))[-3] + 28))

/* Per-frame step of the preview music, while byte 0xD0 of data_0219f010 is
 * set and work buffer 0 holds a valid creation: advances the timing; on a
 * new step it plays the song of gShopKind (wrapping to the start after
 * pattern_count patterns): each melodic note of the step on sound player
 * 11 + track (PlayPreviewNote) and each drum on player 15
 * (PlayPreviewDrum), and restarts the step timing when
 * anything played. */
extern "C" void UpdatePreviewMusic(ShopScene *scene) {
  if (target_0219f010[0xD0]) {
    u8 *data = gSaveManager + 0x3000;
    if (data && IsCreationHeaderValid(data)) {
      SeekTempoTiming(SHOP_MUSIC_TIMING(scene), FRAME_TIME(scene));
      if (!SHOP_MUSIC_TIMING(scene)->stepReached)
        return;
      u8 *song = 0;
      switch (gShopKind) {
      case 0:
        song = gShopGameSong;
        break;
      case 1:
        song = gShopRecordSong;
        break;
      }
      /* song[2]: MusicSong.pattern_count, read unsigned. */
      if (SHOP_MUSIC_TIMING(scene)->step >= song[2] * MUSIC_STEPS) {
        InitTempoTiming(SHOP_MUSIC_TIMING(scene), 0);
        SeekTempoTiming(SHOP_MUSIC_TIMING(scene), FRAME_TIME(scene));
      }
      int step = SHOP_MUSIC_TIMING(scene)->step;
      int measure = step / MUSIC_STEPS, beat = step % MUSIC_STEPS;
      int played = 0;
      /* song[6]: MusicSong.pattern_slots. */
      if (measure < song[6]) {
        u8 *pattern = song + MUSIC_SONG_PATTERNS_OFFSET + measure * MUSIC_PATTERN_SIZE;
        for (int i = 0; i < MUSIC_MELODIC_TRACKS; i++) {
          int note = *(signed char *)(pattern + beat + i * MUSIC_STEPS); /* notes[i][beat] */
          if (note != MUSIC_NO_NOTE) {
            PlayPreviewNote(scene, song, pattern, i + SHOP_MUSIC_FIRST_PLAYER, i, note);
            played = 1;
          }
        }
        for (int i = 0; i < MUSIC_DRUM_ROWS; i++) {
          /* drums[i][beat] */
          int drum = *(signed char *)(pattern + beat + i * MUSIC_STEPS + MUSIC_PATTERN_DRUMS_OFFSET);
          if (drum != MUSIC_NO_NOTE) {
            PlayPreviewDrum(scene, song, pattern, SHOP_MUSIC_DRUM_PLAYER, drum);
            played = 1;
          }
        }
        if (played)
          SeekTempoTiming(SHOP_MUSIC_TIMING(scene), 0);
      }
    }
  }
}
