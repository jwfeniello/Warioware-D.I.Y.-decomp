/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceInstrumentDemoPlayback_021dfc94 ov018_021dfc94_usa_AdvanceInstrumentDemoPlayback_v0
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"

/* Demo phrase played when an instrument is picked: a volume index and 16 notes. */
struct InstrumentDemo {
  s8 volume, pad[3], notes[16];
};
/* Demo phrase for a drum kit: a volume index and 16 steps of 4 drum hits. */
struct DrumDemo {
  s8 volume, pad[3], notes[16][4];
};

extern "C" {
extern InstrumentDemo target_021fbcf8[]; /* per instrument */
extern DrumDemo target_021fb858[];       /* per drum kit */
extern u8 target_0219f010[], target_021fb128[]; /* target_021fb128: volume index -> volume */
void NNS_SndArcPlayerStartSeqArcEx(u8 *, int, int, int, int, int), NNS_SndPlayerSetVolume(u8 *, int),
    SetEntryAnimation(u8 *, int, int);
}

/* The instrument picker's fields used here (see SelectTrackInstrument). */
struct InstrumentPicker {
  u8 pad[0x8240];
  u8 handles[MUSIC_TRACKS][8]; /* 0x8240 sound handle per track */
  MusicSong *song;             /* 0x8268 */
  int patternIndex;            /* 0x826C */
  int track;                   /* 0x8270 */
  u8 instrument;               /* 0x8274 */
  u8 pad8275;
  u8 demoPlaying;              /* 0x8276 */
  u8 pad8277;
  int demoStep;                /* 0x8278 */
};

#define DEMO_STEP_TICKS 0x7800
#define DEMO_STEPS 16

/* Plays the next step of the instrument picker's demo phrase once the clock
 * at clock+12 has gathered DEMO_STEP_TICKS: for a melodic track, the demo note
 * of the track's instrument; for the rhythm track, the up to four drum hits of
 * the kit. Sounds start the same way the song player does (seqArc inst/8,
 * index (inst%8)*25+note; drums seqArc 6, index kit*14+drum). If the playing
 * flag (byte 0x8276) is clear, the demo is ended by setting the step to 16.
 */
extern "C" void AdvanceInstrumentDemoPlayback_021dfc94(u8 *self, u8 *clock) {
  InstrumentPicker *picker = (InstrumentPicker *)self;
  if (!target_0219f010[208] || *(int *)(clock + 12) < DEMO_STEP_TICKS || picker->demoStep >= DEMO_STEPS)
    return;
  *(int *)(clock + 12) -= DEMO_STEP_TICKS;
  if (picker->demoPlaying) {
    int track = picker->track;

    if (track != 4) {
      MusicSong *song = picker->song;
      int pattern = picker->patternIndex;
      int inst = (u8)song->patterns[pattern].instrument[track];
      /* target_021fbcf8[inst].notes[demoStep]; the byte-offset form is
       * needed to match. */
      int note = ((s8 *)target_021fbcf8 + inst * 20)[picker->demoStep + 4];
      int volume = target_021fbcf8[inst].volume;
      if (note != MUSIC_NO_NOTE) {
        NNS_SndArcPlayerStartSeqArcEx(picker->handles[track], 11, -1, -1, inst / 8, inst % 8 * 25 + note);
        NNS_SndPlayerSetVolume(picker->handles[picker->track], target_021fb128[volume]);
        SetEntryAnimation(self + 0x458, 0, 1);
      }
    } else {
      MusicSong *song = picker->song;
      int pattern = picker->patternIndex;
      int kit = (u8)song->patterns[pattern].drum_kit;
      /* target_021fb858[kit].volume and .notes[demoStep][i] below; the
       * byte-offset forms are needed to match. */
      int volume = *((s8 *)target_021fb858 + kit * 0x44);
      for (int i = 0; i < MUSIC_DRUM_ROWS; ++i) {
        int drum = ((s8 *)target_021fb858 + kit * 0x44 + i)[picker->demoStep * 4 + 4];
        if (drum != MUSIC_NO_NOTE) {
          NNS_SndArcPlayerStartSeqArcEx(picker->handles[4], 15, -1, -1, 6, kit * 14 + drum);
          NNS_SndPlayerSetVolume(picker->handles[4], target_021fb128[volume]);
          SetEntryAnimation(self + 0x3eb0, 0, 1);
        }
      }
    }
    ++picker->demoStep;
  } else
    picker->demoStep = DEMO_STEPS;
}
