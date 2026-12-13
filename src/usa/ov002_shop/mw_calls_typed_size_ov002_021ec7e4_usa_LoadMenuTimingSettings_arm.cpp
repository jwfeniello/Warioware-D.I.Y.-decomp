/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartPreviewMusic ov002_021ec7e4_usa_LoadMenuTimingSettings
#define InitTempoTiming target_020346e8
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
extern int gShopKind;
extern u8 gShopRecordSong[], gShopGameSong[];
void InitTempoTiming(ShopMusicTiming *, int);
}

/* Starts the preview music of the chosen creation: sets musicPlaying,
 * starts the timing at step 0 and takes the swing and the tempo from the
 * song of gShopKind (a game's or a record's, in work buffer 0): bpm
 * 60 + 10 * tempo, or 120 for tempo -1. Without a song (comics) the swing
 * is 0 and the bpm 120. The song is read as bytes: [0] swing, [1] tempo
 * (unsigned, so the test for -1 never holds). */
extern "C" void StartPreviewMusic(ShopScene *scene) {
  scene->musicPlaying = 1;
  InitTempoTiming(SHOP_MUSIC_TIMING(scene), 0);
  u8 *song = 0;
  switch (gShopKind) {
  case 0:
    song = gShopGameSong;
    break;
  case 1:
    song = gShopRecordSong;
    break;
  }
  if (song) {
    SHOP_MUSIC_TIMING(scene)->swing = song[0];
    int tempo = song[1];
    SHOP_MUSIC_TIMING(scene)->bpm = tempo == -1 ? 120 : 60 + tempo * 10;
  } else {
    SHOP_MUSIC_TIMING(scene)->swing = 0;
    SHOP_MUSIC_TIMING(scene)->bpm = 120;
  }
}
