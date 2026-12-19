/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceInstrumentDemoPlayback_021dfc94 ov018_021dfc94_usa_AdvanceInstrumentDemoPlayback_v0
#define AdvanceInstrumentDemoPlayback_021dfc94_data_021fbcf8 target_021fbcf8
#define AdvanceInstrumentDemoPlayback_021dfc94_data_021fb858 target_021fb858
#define NNS_SndArcPlayerStartSeqArcEx target_0208e9f8
#define NNS_SndPlayerSetVolume target_0208c368
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* Demo phrase played when an instrument is picked: a volume index and 16 notes. */
struct InstrumentDemo {
  s8 volume, pad[3], notes[PICKER_DEMO_STEPS];
};
/* Demo phrase for a drum kit: a volume index and 16 steps of 4 drum hits. */
struct DrumDemo {
  s8 volume, pad[3], notes[PICKER_DEMO_STEPS][MUSIC_DRUM_ROWS];
};

extern "C" {
extern InstrumentDemo AdvanceInstrumentDemoPlayback_021dfc94_data_021fbcf8[]; /* per instrument */
extern DrumDemo AdvanceInstrumentDemoPlayback_021dfc94_data_021fb858[];       /* per drum kit */
extern u8 target_0219f010[], target_021fb128[]; /* target_021fb128: volume index -> volume */
void NNS_SndArcPlayerStartSeqArcEx(MusicSound *, int, int, int, int, int), NNS_SndPlayerSetVolume(MusicSound *, int),
    SetEntryAnimation(MusicWidget *, int, int);
}

#define DEMO_PLAYER 11       /* player number of the melodic demo notes */
#define DEMO_DRUM_PLAYER 15
#define DRUM_SEQ_ARC 6

/* Plays the next step of the picker's demo phrase once the clock at
 * clock+12 has gathered MUSIC_STEP_TIME (it is probably a timing object):
 * for a melodic track, the demo note of the track's instrument; for the
 * rhythm track, the up to four drum hits of the kit. Sounds start the same
 * way the song player does (archive instrument / 8, sequence
 * (instrument % 8) * 25 + note; drums archive 6, sequence kit * 14 + drum).
 * Nothing happens while byte 208 of target_0219f010 is 0. If demoPlaying
 * is clear, the demo ends (demoStep = 16). */
extern "C" void AdvanceInstrumentDemoPlayback_021dfc94(MusicInstrumentPicker *picker, u8 *clock) {
  if (!target_0219f010[208] || *(int *)(clock + 12) < MUSIC_STEP_TIME || picker->demoStep >= PICKER_DEMO_STEPS)
    return;
  *(int *)(clock + 12) -= MUSIC_STEP_TIME;
  if (picker->demoPlaying) {
    int track = picker->track;

    if (track != MUSIC_RHYTHM_TRACK) {
      MusicSong *song = picker->song;
      int pattern = picker->pattern;
      int inst = (u8)song->patterns[pattern].instrument[track];
      /* AdvanceInstrumentDemoPlayback_021dfc94_data_021fbcf8[inst].notes[demoStep]; the byte-offset form is
       * needed to match. */
      int note = ((s8 *)AdvanceInstrumentDemoPlayback_021dfc94_data_021fbcf8 + inst * sizeof(InstrumentDemo))[picker->demoStep + 4];
      int volume = AdvanceInstrumentDemoPlayback_021dfc94_data_021fbcf8[inst].volume;
      if (note != MUSIC_NO_NOTE) {
        NNS_SndArcPlayerStartSeqArcEx(&picker->sounds[track], DEMO_PLAYER, -1, -1, inst / MUSIC_INSTRUMENT_GROUP,
                                      inst % MUSIC_INSTRUMENT_GROUP * MUSIC_NOTE_SLOTS + note);
        NNS_SndPlayerSetVolume(&picker->sounds[picker->track], target_021fb128[volume]);
        SetEntryAnimation(&picker->widgets458[0], 0, 1);
      }
    } else {
      MusicSong *song = picker->song;
      int pattern = picker->pattern;
      int kit = (u8)song->patterns[pattern].drum_kit;
      /* AdvanceInstrumentDemoPlayback_021dfc94_data_021fb858[kit].volume and .notes[demoStep][i] below; the
       * byte-offset forms are needed to match. */
      int volume = *((s8 *)AdvanceInstrumentDemoPlayback_021dfc94_data_021fb858 + kit * sizeof(DrumDemo));
      for (int i = 0; i < MUSIC_DRUM_ROWS; ++i) {
        int drum = ((s8 *)AdvanceInstrumentDemoPlayback_021dfc94_data_021fb858 + kit * sizeof(DrumDemo) + i)[picker->demoStep * 4 + 4];
        if (drum != MUSIC_NO_NOTE) {
          NNS_SndArcPlayerStartSeqArcEx(&picker->sounds[MUSIC_RHYTHM_TRACK], DEMO_DRUM_PLAYER, -1, -1,
                                        DRUM_SEQ_ARC, kit * MUSIC_DRUM_IDS + drum);
          NNS_SndPlayerSetVolume(&picker->sounds[MUSIC_RHYTHM_TRACK], target_021fb128[volume]);
          SetEntryAnimation(&picker->widgets3EB0[0], 0, 1);
        }
      }
    }
    ++picker->demoStep;
  } else
    picker->demoStep = PICKER_DEMO_STEPS;
}
