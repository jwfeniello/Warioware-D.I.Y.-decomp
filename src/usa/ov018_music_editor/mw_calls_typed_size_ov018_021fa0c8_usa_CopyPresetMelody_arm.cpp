/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyPresetMelody ov018_021fa0c8_usa_CopyPresetMelody
/* NAMES END */
typedef signed char s8;
#include "wwdiy/music_editor.h"
/* The preset, re-read through the panel at each use; a local pointer to
 * it compiles differently. */
#define PRESET (panel->melodyPresets[panel->melodyRhythms[0]])
/* The higher of two notes. */
inline s8 maxNote(s8 a, s8 b) { return a >= b ? a : b; }

/* Style 5: resets lowestNote / highestNote, then copies preset
 * melodyRhythms[0] of melodyPresets (volume, instrument and notes) into
 * track 0 of each generated pattern and widens lowestNote / highestNote to
 * its notes. */
extern "C" void CopyPresetMelody(SongGeneratorPanel *panel, MusicPattern *patterns) {
  panel->lowestNote = 24;
  panel->highestNote = 0;
  for (int bar = 0; bar < panel->chordCount / 4; ++bar) {
    patterns[bar].volume[0] = PRESET.volume;
    patterns[bar].instrument[0] = PRESET.instrument;
    for (int i = 0; i < MUSIC_STEPS; ++i) {
      patterns[bar].notes[0][i] = PRESET.notes[i];
      if (PRESET.notes[i] != -1) {
        s8 lowest = panel->lowestNote;
        s8 note = PRESET.notes[i];
        if (lowest > note)
          lowest = note;
        panel->lowestNote = lowest;
        panel->highestNote = maxNote(panel->highestNote, PRESET.notes[i]);
      }
    }
  }
}
