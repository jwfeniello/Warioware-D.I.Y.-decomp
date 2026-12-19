/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComposeGeneratedSong ov018_021f8678_usa_ComposeGeneratedSong
#define TransposeGeneratedNotes target_021fa330
#define CopyPresetDrums target_021fa2ac
#define gRandom target_01ffe200
#define ComposeGeneratedSong_data_02200bf0 target_02200bf0
#define ComposeGeneratedSong_data_0220056c target_0220056c
#define ComposeGeneratedSong_data_02200570 target_02200570
#define ComposeGeneratedSong_data_02200580 target_02200580
#define ComposeGeneratedSong_data_02200578 target_02200578
#define ComposeGeneratedSong_data_022004b8 target_022004b8
#define ComposeGeneratedSong_data_022004d0 target_022004d0
#define ComposeGeneratedSong_data_02200488 target_02200488
#define ComposeGeneratedSong_data_022004a0 target_022004a0
#define ComposeGeneratedSong_data_0220c4fc target_0220c4fc
#define ComposeGeneratedSong_data_0220c4f0 target_0220c4f0
#define ComposeGeneratedSong_data_0220c4e4 target_0220c4e4
#define NextMicrogameRandomValue target_01ff8024
#define GenerateChordSequence_021f9a60 target_021f9a60
#define ChooseGeneratedRhythmPatterns target_021f9c64
#define GenerateSongMelody target_021f9cf4
#define GenerateSongBass target_021f9ee0
#define CopyPresetMelody target_021fa0c8
#define CopyPresetBass target_021fa1c0
#define GenerateSongDrums target_021f9fdc
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gRandom[]; /* random number state */
extern GeneratorChord ComposeGeneratedSong_data_02200bf0[GENERATOR_STYLES][7]; /* 7 chords per style */
extern u8 ComposeGeneratedSong_data_0220056c[];              /* preset groups (of 3) per level */
extern u8 ComposeGeneratedSong_data_02200570[], ComposeGeneratedSong_data_02200580[]; /* instrument of track 0 / 1 per style */
extern u8 ComposeGeneratedSong_data_02200578[];              /* drum kit per style */
extern GeneratorPhrase *ComposeGeneratedSong_data_022004b8[];
extern GeneratorRhythm *ComposeGeneratedSong_data_022004d0[], *ComposeGeneratedSong_data_02200488[];
extern GeneratorDrumPattern *ComposeGeneratedSong_data_022004a0[];
extern GeneratorPreset *ComposeGeneratedSong_data_0220c4fc[], *ComposeGeneratedSong_data_0220c4f0[];
extern GeneratorRhythmPreset *ComposeGeneratedSong_data_0220c4e4[];
unsigned NextMicrogameRandomValue(void *);
void GenerateChordSequence_021f9a60(SongGeneratorPanel *),
    ChooseGeneratedRhythmPatterns(SongGeneratorPanel *),
    GenerateSongMelody(SongGeneratorPanel *, MusicPattern *),
    GenerateSongBass(SongGeneratorPanel *, MusicPattern *),
    CopyPresetMelody(SongGeneratorPanel *, MusicPattern *),
    CopyPresetBass(SongGeneratorPanel *, MusicPattern *),
    TransposeGeneratedNotes(SongGeneratorPanel *, signed char *, int, int, int),
    GenerateSongDrums(SongGeneratorPanel *, MusicPattern *),
    CopyPresetDrums(SongGeneratorPanel *, MusicPattern *);
}
#define NEXT_RANDOM() (NextMicrogameRandomValue(randomState))

/* Fills `patterns` (`count` of them) with a generated song in `style`
 * (0-5) at `level` (0-2, others become 1). Styles 0-4 pick the style's
 * tables, then build the chord sequence, the rhythms, the melody (track 0)
 * and the bass (track 1); style 5 picks a random preset group for the
 * level and copies a preset melody and bass from it. Then tracks 0 and 1
 * are transposed by a random amount that keeps the notes generated
 * (lowestNote / highestNote) inside the allowed range, and for styles 0-4
 * the drums are added and tracks 0, 1 and rhythm get volume 3 and the
 * style's instruments and drum kit. Style 5 instead copies its preset
 * drum track (CopyPresetDrums). The table pointers are
 * cleared again at the end. Does nothing without patterns, for a style
 * outside 0-5, or for 2 patterns or more (count * 4 chords must stay below
 * 8), so it composes one pattern. */
extern "C" void ComposeGeneratedSong(SongGeneratorPanel *panel, MusicPattern *patterns,
                                     int count, int style,
                                     int level) {
  u8 *randomState = gRandom;
  if (!patterns || style < 0 || style >= GENERATOR_STYLES)
    return;
  panel->chordCount = count * 4;
  if (panel->chordCount >= GENERATOR_MAX_CHORDS)
    return;
  panel->style = style;
  switch (panel->style) {
  case 0:
  case 2:
  case 3:
  case 5:
    panel->altScale = 0;
    break;
  case 1:
  case 4:
    panel->altScale = 1;
    break;
  default:
    panel->altScale = NEXT_RANDOM() & 1 ? 1 : 0;
    break;
  }
  switch (level) {
  default:
    level = 1;
  case 1:
    panel->phraseLevel = 2;
    break;
  case 0:
    panel->phraseLevel = 1;
    break;
  case 2:
    panel->phraseLevel = 4;
    break;
  }
  if (panel->style != GENERATOR_STYLE_PRESET) {
    panel->chordTable = ComposeGeneratedSong_data_02200bf0[panel->style];
    panel->phraseTable = ComposeGeneratedSong_data_022004b8[panel->style];
    panel->melodyRhythmTable = ComposeGeneratedSong_data_022004d0[panel->style];
    panel->bassRhythmTable = ComposeGeneratedSong_data_02200488[panel->style];
    panel->drumTable = ComposeGeneratedSong_data_022004a0[panel->style];
    GenerateChordSequence_021f9a60(panel);
    ChooseGeneratedRhythmPatterns(panel);
    GenerateSongMelody(panel, patterns);
    GenerateSongBass(panel, patterns);
  } else {
    panel->melodyPresets = ComposeGeneratedSong_data_0220c4fc[level];
    panel->bassPresets = ComposeGeneratedSong_data_0220c4f0[level];
    panel->rhythmPresets = ComposeGeneratedSong_data_0220c4e4[level];
    panel->melodyRhythms[0] = NEXT_RANDOM() % (ComposeGeneratedSong_data_0220056c[level] * 3);
    panel->accompaniment = panel->melodyRhythms[0] / 3 * 3 + NEXT_RANDOM() % 3;
    CopyPresetMelody(panel, patterns);
    CopyPresetBass(panel, patterns);
  }
  int lowerBound = 0, upperBound = 24;
  if (panel->style != GENERATOR_STYLE_PRESET) {
    lowerBound = 5;
    upperBound = 21;
  }
  s8 lowestNote = panel->lowestNote;
  int transpose = 0;
  /* The original pitch, and every shift that keeps the notes inside
   * lowerBound..upperBound. */
  int transposeOptions[48];
  int optionCount = 0;
  transposeOptions[optionCount++] = 0;
  for (; lowerBound < lowestNote; ++lowerBound)
    transposeOptions[optionCount++] = lowerBound - lowestNote;
  s8 highestNote = panel->highestNote;
  for (; upperBound > highestNote; --upperBound)
    transposeOptions[optionCount++] = upperBound - highestNote;
  if (optionCount)
    transpose = transposeOptions[NEXT_RANDOM() % optionCount];
  int minPitch = 0, maxPitch = 24;
  if (panel->style != GENERATOR_STYLE_PRESET) {
    if (transpose == 4 || transpose == 5) {
      minPitch = 2;
      maxPitch = 13;
    } else {
      minPitch = 4;
      maxPitch = 15;
    }
  }
  for (int i = 0; i < count; ++i) {
    MusicPattern *pattern = &patterns[i];
    TransposeGeneratedNotes(panel, pattern->notes[0], transpose, 0, 24);
    TransposeGeneratedNotes(panel, pattern->notes[1], transpose, minPitch, maxPitch);
  }
  if (panel->style != GENERATOR_STYLE_PRESET) {
    GenerateSongDrums(panel, patterns);
    for (int i = 0; i < count; ++i) {
      MusicPattern *pattern = &patterns[i];
      pattern->volume[0] = 3;
      pattern->volume[1] = 3;
      pattern->volume[MUSIC_RHYTHM_TRACK] = 3;
      pattern->instrument[0] = ComposeGeneratedSong_data_02200570[panel->style];
      pattern->instrument[1] = ComposeGeneratedSong_data_02200580[panel->style];
      pattern->drum_kit = ComposeGeneratedSong_data_02200578[panel->style];
    }
    panel->chordTable = 0;
    panel->melodyRhythmTable = 0;
    panel->bassRhythmTable = 0;
    panel->drumTable = 0;
    panel->phraseTable = 0;
  } else {
    CopyPresetDrums(panel, patterns);
    panel->melodyPresets = 0;
    panel->bassPresets = 0;
    panel->rhythmPresets = 0;
  }
}
