/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateArrangementPreviewPlayback ov018_021f3d84_usa_UpdateArrangementPreviewPlayback
#define ComputeMusicPlaybackPosition target_02034728
#define StartAnimationSimple target_0200d730
#define gMusicSong target_021a2c1c
#define IsArrangementMode5 target_021f7928
#define InitTempoTiming target_020346e8
#define SelectArrangementSlot target_021f6df4
#define StartSongRecordPreview target_021f42e8
#define PlayChannelPatternPreview_021f41a4 target_021f41a4
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateAnimationTimer target_0200d814
#define GetCurrentSoundSelectionByte target_021f78a0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
extern "C" {
extern u8 *gMusicSong, target_021a2b75;
extern int target_021a2bf4, target_021a2bfc, target_021a2c0c;
int IsArrangementMode5(u8 *), GetCurrentSoundSelectionByte(u8 *);
void ComputeMusicPlaybackPosition(void *, int), InitTempoTiming(void *, int),
    SelectArrangementSlot(u8 *, int, int), StartSongRecordPreview(u8 *, int, int, int),
    PlayChannelPatternPreview_021f41a4(u8 *, int, int, int, int), SetSpriteAnimationIndex(void *, short),
    UpdateAnimationTimer(void *), StartAnimationSimple(void *, int, int);
}
static inline int tempo(u8 *s) {
  int t = GetCurrentSoundSelectionByte(s);
  return t == -1 ? 120 : t * 10 + 60;
}
static inline int delta(u8 *s) { return *(int *)(s + (*(int **)s)[-3] + 28); }
#define I(off) (*(int *)(s + (off)))

extern "C" void UpdateArrangementPreviewPlayback(u8 *s) {
  if (!I(0x1bd50))
    ComputeMusicPlaybackPosition(s + 0x1c5e4, delta(s));
  int now = I(0x1c5f8) / tempo(s) * 120;
  int t = tempo(s);
  if (now >= gMusicSong[2] * 0xf0000 / t * 120 && !IsArrangementMode5(s)) {
    SelectArrangementSlot(s, 0, 0);
    InitTempoTiming(s + 0x1c5e4, 0);
  }
  if (!s[0x1c5fc])
    return;
  if (IsArrangementMode5(s)) {
    int beat = I(0x1c5f0);
    if (beat >= (target_021a2bf4 + 1) * 32 || beat < target_021a2bf4 * 32) {
      InitTempoTiming(s + 0x1c5e4, target_021a2bf4 * 32);
      ComputeMusicPlaybackPosition(s + 0x1c5e4, delta(s));
    }
  } else if (I(0x1c5f0) >= gMusicSong[2] * 32) {
    InitTempoTiming(s + 0x1c5e4, 0);
    ComputeMusicPlaybackPosition(s + 0x1c5e4, delta(s));
  }
  int next = I(0x1c5f8) / 0xf0000;
  if (!IsArrangementMode5(s) && next != target_021a2bfc)
    SelectArrangementSlot(s, next, 0);
  int beat = I(0x1c5f0), bar = beat / 32, step = beat % 32;
  s8 *p = (s8 *)(gMusicSong + 7) + bar * 276;
  int played = 0;
  if ((s[0x1c5d0] && s[0x1c5d2]) || target_021a2b75) {
    int track = I(0x209ec);
    if (target_021a2b75)
      track = target_021a2c0c;
    if (track == 4) {
      for (int i = 0; i < 4; ++i) {
        int n = (p + step + i * 32)[128];
        if (n != -1) {
          StartSongRecordPreview(s, bar, 15, n);
          played = 1;
        }
      }
    } else {
      int n = (p + track * 32)[step];
      if (n != -1) {
        PlayChannelPatternPreview_021f41a4(s, bar, track + 11, track, n);
        played = 1;
      }
    }
  } else {
    for (int i = 0; i < 4; ++i) {
      int n = (p + step)[i * 32];
      if (n != -1) {
        PlayChannelPatternPreview_021f41a4(s, bar, i + 11, i, n);
        played = 1;
      }
    }
    for (int i = 0; i < 4; ++i) {
      int n = (p + step + i * 32)[128];
      if (n != -1) {
        StartSongRecordPreview(s, bar, 15, n);
        played = 1;
      }
    }
  }
  if (played) {
    SetSpriteAnimationIndex(s + 0xdadc, 144);
    UpdateAnimationTimer(s + 0xda38);
    StartAnimationSimple(s + 0xda38, 0, -1);
    StartAnimationSimple(s + 0xda38, 9, 143);
    SetSpriteAnimationIndex(s + 0xdc4c, 147);
    UpdateAnimationTimer(s + 0xdba8);
    StartAnimationSimple(s + 0xdba8, 0, -1);
    StartAnimationSimple(s + 0xdba8, 9, 146);
    ComputeMusicPlaybackPosition(s + 0x1c5e4, 0);
  }
}
