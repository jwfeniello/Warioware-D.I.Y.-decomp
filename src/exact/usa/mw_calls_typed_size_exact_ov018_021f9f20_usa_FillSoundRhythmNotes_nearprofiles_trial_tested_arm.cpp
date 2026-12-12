/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FillChordRootRhythmTrack ov018_021f9f20_usa_FillSoundRhythmNotes_v0
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* Fills the bass track `notes` of a pattern: each of the four chords
 * plays its root (one octave up if below slot 4) on the steps of the
 * accompaniment rhythm, -1 on the others. */
extern "C" void FillChordRootRhythmTrack(SongGeneratorPanel *panel, s8 *notes) {
    GeneratorRhythm rhythm = panel->bassRhythmTable[panel->accompaniment];
    for (int i = 0; i < 4; i++) {
        s8 *row;
        int used = 0;
        s8 root = panel->chords[i].notes[0];
        row = notes + i * 8;
        if (root < 4)
            root += 12;
        for (int j = 0; j < 8; j++) {
            if (((rhythm.steps >> (7 - j)) & 1) && used < rhythm.count) {
                row[j] = root;
                used++;
            } else
                row[j] = -1;
        }
    }
}
