/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceMenuMusicSequence ov002_021ec888_usa_AdvanceMenuMusicSequence
#define ComputeMusicPlaybackPosition target_02034728
#define IsValidArchiveHeader target_0202da58
#define InitTempoTiming target_020346e8
#define ConfigureMenuMusicTrack target_021eca48
#define UpdateMenuMusicTrackParams target_021ecb58
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a5d24[], target_0219f010[], target_021a2d24[],
    target_021a5e24[], target_021b167e[];
extern int target_021a2c04;
int IsValidArchiveHeader(u8 *);
void InitTempoTiming(u8 *, int), ComputeMusicPlaybackPosition(u8 *, int),
    ConfigureMenuMusicTrack(u8 *, u8 *, u8 *, int, int, int),
    UpdateMenuMusicTrackParams(u8 *, u8 *, u8 *, int, int);
}

extern "C" void AdvanceMenuMusicSequence(u8 *scene) {
  if (target_0219f010[208]) {
    u8 *data = target_021a2d24 + 0x3000;
    if (data && IsValidArchiveHeader(data)) {
      ComputeMusicPlaybackPosition(scene + 0x2ea20,
                      *(int *)(scene + (*(int **)(scene))[-3] + 28));
      if (!scene[0x2ea38])
        return;
      u8 *song = 0;
      switch (target_021a2c04) {
      case 0:
        song = target_021b167e;
        break;
      case 1:
        song = target_021a5e24;
        break;
      }
      if (*(int *)(scene + 0x2ea2c) >= song[2] * 32) {
        InitTempoTiming(scene + 0x2ea20, 0);
        ComputeMusicPlaybackPosition(scene + 0x2ea20,
                        *(int *)(scene + (*(int **)(scene))[-3] + 28));
      }
      int tick = *(int *)(scene + 0x2ea2c);
      int measure = tick / 32, beat = tick % 32;
      int played = 0;
      if (measure < song[6]) {
        u8 *pattern = song + 7 + measure * 276;
        for (int i = 0; i < 4; i++) {
          int note = *(signed char *)(pattern + beat + i * 32);
          if (note != -1) {
            ConfigureMenuMusicTrack(scene, song, pattern, i + 11, i, note);
            played = 1;
          }
        }
        for (int i = 0; i < 4; i++) {
          int drum = *(signed char *)(pattern + beat + i * 32 + 128);
          if (drum != -1) {
            UpdateMenuMusicTrackParams(scene, song, pattern, 15, drum);
            played = 1;
          }
        }
        if (played)
          ComputeMusicPlaybackPosition(scene + 0x2ea20, 0);
      }
    }
  }
}
