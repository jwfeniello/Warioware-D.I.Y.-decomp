/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePatternPlaybackPosition ov027_021e0990_usa_UpdatePatternPlaybackPosition
#define ComputeMusicPlaybackPosition target_02034728
#define InitTempoTiming target_020346e8
#define UpdateSoundItemEntryAnimation target_021e1030
#define RefreshSelectedItemHighlight target_021e1204
#define _s32_div_f target_020b3f68
#define PlaySceneInstrumentVoice target_021e0c74
#define PlaySceneSequenceVoice target_021e0e3c
#define UpdatePatternPlaybackRotation target_021e11bc
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
extern "C" {
extern u8 target_021cad24[];
int _s32_div_f(int, int);
void ComputeMusicPlaybackPosition(u8 *, int), InitTempoTiming(u8 *, int),
    UpdateSoundItemEntryAnimation(u8 *, int), RefreshSelectedItemHighlight(u8 *),
    PlaySceneInstrumentVoice(u8 *, int, int, int, int),
    PlaySceneSequenceVoice(u8 *, int, int, int), UpdatePatternPlaybackRotation(u8 *);
}

struct SongTrack {
  signed char notes[4][32], drums[4][32], config[20];
};

extern "C" void UpdatePatternPlaybackPosition(u8 *s) {
  s32 currentPattern;
  s32 previousPattern;
  s32 nextPattern;
  s32 followingPattern;
  s32 patternBeforeAdvance;
  s32 tick;
  s32 pattern;
  s32 songStep;
  s32 channel;
  s32 drum;
  s8 note;
  s8 drumNote;

  u8 playing;

  *(s32 *)(s + 0xD1CC) = 0x1000;
  playing = *(u8 *)(s + 0xD15C);
  if ((playing == 0) && (*(u8 *)(s + 0xD19C) == 0)) {

  } else {
    songStep = 0;
    if (playing != 0) {
      songStep +=
          (*(s32 *)(s + 0xD1CC) * *(int *)(s + ((int **)s)[0][-3] + 28)) >> 0xC;
    }
    if (*(u8 *)(s + 0xD19C) != 0) {
      songStep += _s32_div_f(*(s32 *)(s + 0xD1A0), 3);
    }
    ComputeMusicPlaybackPosition(s + 0xD1A4, songStep);
  }
  if (*(u8 *)(s + 0xD1BC) != 0) {
    patternBeforeAdvance = *(s32 *)(s + 0xD160);
    if (*(s32 *)(s + 0xD1B0) >= ((patternBeforeAdvance + 1) << 5)) {
      if (*(u8 *)(s + 0xD168) != 0) {
        *(s32 *)(s + 0xD164) = patternBeforeAdvance;
      } else {
        *(s32 *)(s + 0xD160) = *(s32 *)(s + 0xD164);
        nextPattern = *(s32 *)(s + 0xD164) + 1;
        *(s32 *)(s + 0xD164) = nextPattern;
        if (nextPattern >= (*(u8 **)(target_021cad24 + 0xb2c))[0x102]) {
          *(s32 *)(s + 0xD164) = 0;
        }
      }
      InitTempoTiming(s + 0xD1A4, *(s32 *)(s + 0xD160) << 5);
      ComputeMusicPlaybackPosition(s + 0xD1A4, *(int *)(s + ((int **)s)[0][-3] + 28));
      if (*(u8 *)(s + 0xD168) == 0) {
        UpdateSoundItemEntryAnimation(s, *(s32 *)(s + 0xD160));
        RefreshSelectedItemHighlight(s);
      }
    }
    int position = *(volatile s32 *)(s + 0xD1B0);
    currentPattern = *(s32 *)(s + 0xD160);
    if (position < (currentPattern << 5)) {
      previousPattern = currentPattern - 1;
      *(s32 *)(s + 0xD160) = previousPattern;
      if (previousPattern < 0) {
        *(s32 *)(s + 0xD160) = ((*(u8 **)(target_021cad24 + 0xb2c))[0x102] - 1);
      }
      followingPattern = *(s32 *)(s + 0xD160) + 1;
      *(s32 *)(s + 0xD164) = followingPattern;
      if (followingPattern >= (*(u8 **)(target_021cad24 + 0xb2c))[0x102]) {
        *(s32 *)(s + 0xD164) = 0;
      }
      InitTempoTiming(s + 0xD1A4, (*(s32 *)(s + 0xD160) + 1) << 5);
      ComputeMusicPlaybackPosition(s + 0xD1A4, *(int *)(s + ((int **)s)[0][-3] + 28));
      UpdateSoundItemEntryAnimation(s, *(s32 *)(s + 0xD160));
      RefreshSelectedItemHighlight(s);
    }
    tick = *(s32 *)(s + 0xD1B0);
    pattern = tick / 32;
    SongTrack *tracks =
        (SongTrack *)((*(u8 **)(target_021cad24 + 0xb2c)) + 0x107);
    channel = 0;

    do {
      if ((*(u8 *)(((s + channel)) + 0xD169) != 0) &&
          (note = tracks[pattern].notes[channel][tick % 32], (note != -1))) {
        PlaySceneInstrumentVoice(s, pattern, channel + 0xB, channel, note);
        ComputeMusicPlaybackPosition(s + 0xD1A4, 0);
      }
      channel += 1;
    } while (channel < 4);
    drum = 0;
    do {
      if ((*(u8 *)(s + 0xD16D) != 0) &&
          (drumNote = tracks[pattern].drums[drum][tick % 32],
           (drumNote != -1))) {
        PlaySceneSequenceVoice(s, pattern, 0xF, drumNote);
        ComputeMusicPlaybackPosition(s + 0xD1A4, 0);
      }
      drum += 1;
    } while (drum < 4);
  }
  UpdatePatternPlaybackRotation(s);
}
