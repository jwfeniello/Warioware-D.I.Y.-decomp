/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComposeGeneratedSong ov018_021f8678_usa_ComposeGeneratedSong
#define TransposeGeneratedNotes target_021fa330
#define CopyGeneratedPatternToSongRecords target_021fa2ac
#define NextMicrogameRandomValue target_01ff8024
#define GenerateChordSequence_021f9a60 target_021f9a60
#define ChooseGeneratedRhythmPatterns target_021f9c64
#define GenerateArrangementBars target_021f9cf4
#define ProcessGeneratedSongTracks target_021f9ee0
#define CopyPresetMelody target_021fa0c8
#define CopyPresetBass target_021fa1c0
#define FillPercussionRowsForTracks target_021f9fdc
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music.h"
extern "C" {
extern u8 target_01ffe200[], target_02200bf0[], target_0220056c[],
    target_02200570[], target_02200578[], target_02200580[];
extern u8 *target_022004b8[], *target_022004d0[], *target_02200488[],
    *target_022004a0[], *target_0220c4fc[], *target_0220c4f0[],
    *target_0220c4e4[];
unsigned NextMicrogameRandomValue(void *);
void GenerateChordSequence_021f9a60(u8 *), ChooseGeneratedRhythmPatterns(u8 *),
    GenerateArrangementBars(u8 *, MusicPattern *), ProcessGeneratedSongTracks(u8 *, MusicPattern *),
    CopyPresetMelody(u8 *, MusicPattern *), CopyPresetBass(u8 *, MusicPattern *),
    TransposeGeneratedNotes(u8 *, signed char *, int, int, int),
    FillPercussionRowsForTracks(u8 *, MusicPattern *), CopyGeneratedPatternToSongRecords(u8 *, MusicPattern *);
}
#define COMPOSITION_TABLE(off) (*(u8 **)(composer + (off)))
#define SONG_STYLE composer[0x350e]
#define NEXT_RANDOM() (NextMicrogameRandomValue(randomState))

/* Fills `patterns` (count of them in `bars`) with a generated song. Styles
 * 0-4 build chords, rhythm and arrangement from per-style tables; style 5
 * copies a preset melody and bass chosen at random for `level` (0-2, others
 * become 1). Then transposes tracks 0 and 1 by a random amount that keeps
 * them inside the allowed range (the composer's lowest and highest note are
 * at 0x351a/0x351b) and, for styles 0-4, adds percussion and sets volume 3
 * for tracks 0, 1 and rhythm plus the style's instruments and drum kit.
 * Style 5 instead copies its preset's rhythm (CopyGeneratedPatternToSongRecords).
 * The composer's table pointers are cleared again at the end. */
extern "C" void ComposeGeneratedSong(u8 *composer, MusicPattern *patterns,
                                     int bars, int style,
                                     int level) {
  u8 *randomState = target_01ffe200;
  if (!patterns || style < 0 || style >= 6)
    return;
  composer[0x350f] = bars * 4;
  if (composer[0x350f] >= 8)
    return;
  SONG_STYLE = style;
  switch (SONG_STYLE) {
  case 0:
  case 2:
  case 3:
  case 5:
    composer[0x3510] = 0;
    break;
  case 1:
  case 4:
    composer[0x3510] = 1;
    break;
  default:
    composer[0x3510] = NEXT_RANDOM() & 1 ? 1 : 0;
    break;
  }
  switch (level) {
  default:
    level = 1;
  case 1:
    composer[0x350d] = 2;
    break;
  case 0:
    composer[0x350d] = 1;
    break;
  case 2:
    composer[0x350d] = 4;
    break;
  }
  if (SONG_STYLE != 5) {
    COMPOSITION_TABLE(0x3560) = target_02200bf0 + SONG_STYLE * 49;
    COMPOSITION_TABLE(0x3580) = target_022004b8[SONG_STYLE];
    COMPOSITION_TABLE(0x3564) = target_022004d0[SONG_STYLE];
    COMPOSITION_TABLE(0x3568) = target_02200488[SONG_STYLE];
    COMPOSITION_TABLE(0x356c) = target_022004a0[SONG_STYLE];
    GenerateChordSequence_021f9a60(composer);
    ChooseGeneratedRhythmPatterns(composer);
    GenerateArrangementBars(composer, patterns);
    ProcessGeneratedSongTracks(composer, patterns);
  } else {
    COMPOSITION_TABLE(0x3584) = target_0220c4fc[level];
    COMPOSITION_TABLE(0x3588) = target_0220c4f0[level];
    COMPOSITION_TABLE(0x358c) = target_0220c4e4[level];
    composer[0x3511] = NEXT_RANDOM() % (target_0220056c[level] * 3);
    composer[0x3519] = ((s8 *)composer)[0x3511] / 3 * 3 + NEXT_RANDOM() % 3;
    CopyPresetMelody(composer, patterns);
    CopyPresetBass(composer, patterns);
  }
  int lowerBound = 0, upperBound = 24;
  if (SONG_STYLE != 5) {
    lowerBound = 5;
    upperBound = 21;
  }
  s8 lowestNote = ((s8 *)composer)[0x351a];
  int transpose = 0;
  // Include the original pitch alongside every allowed upward and downward
  // shift.
  int transposeOptions[48];
  int optionCount = 0;
  transposeOptions[optionCount++] = 0;
  for (; lowerBound < lowestNote; ++lowerBound)
    transposeOptions[optionCount++] = lowerBound - lowestNote;
  s8 highestNote = ((s8 *)composer)[0x351b];
  for (; upperBound > highestNote; --upperBound)
    transposeOptions[optionCount++] = upperBound - highestNote;
  if (optionCount)
    transpose = transposeOptions[NEXT_RANDOM() % optionCount];
  int minPitch = 0, maxPitch = 24;
  if (SONG_STYLE != 5) {
    if (transpose == 4 || transpose == 5) {
      minPitch = 2;
      maxPitch = 13;
    } else {
      minPitch = 4;
      maxPitch = 15;
    }
  }
  for (int i = 0; i < bars; ++i) {
    MusicPattern *pattern = &patterns[i];
    TransposeGeneratedNotes(composer, pattern->notes[0], transpose, 0, 24);
    TransposeGeneratedNotes(composer, pattern->notes[1], transpose, minPitch, maxPitch);
  }
  if (SONG_STYLE != 5) {
    FillPercussionRowsForTracks(composer, patterns);
    for (int i = 0; i < bars; ++i) {
      MusicPattern *pattern = &patterns[i];
      pattern->volume[0] = 3;
      pattern->volume[1] = 3;
      pattern->volume[4] = 3; /* rhythm */
      pattern->instrument[0] = target_02200570[SONG_STYLE];
      pattern->instrument[1] = target_02200580[SONG_STYLE];
      pattern->drum_kit = target_02200578[SONG_STYLE];
    }
    COMPOSITION_TABLE(0x3560) = 0;
    COMPOSITION_TABLE(0x3564) = 0;
    COMPOSITION_TABLE(0x3568) = 0;
    COMPOSITION_TABLE(0x356c) = 0;
    COMPOSITION_TABLE(0x3580) = 0;
  } else {
    CopyGeneratedPatternToSongRecords(composer, patterns);
    COMPOSITION_TABLE(0x3584) = 0;
    COMPOSITION_TABLE(0x3588) = 0;
    COMPOSITION_TABLE(0x358c) = 0;
  }
}
