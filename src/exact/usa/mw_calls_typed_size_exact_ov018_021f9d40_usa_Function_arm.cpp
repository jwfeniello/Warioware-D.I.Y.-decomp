/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GenerateMelodyPhraseNotes ov018_021f9d40_usa_Function
#define BuildGeneratorMelodicPhrase target_021fa5a8
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/music_editor.h"

/* A chord passed by value. */
struct ChordBytes {
    u8 b[7];
};
/* The eight phrase notes, copied as one object. */
struct PhraseNotes {
    u8 b[8];
};
/* A copy of BuildGeneratorMelodicPhrase's output. */
struct PhraseCopy {
    u8 noteCount;
    u8 note;
    s8 notes[8];
};

extern "C" void BuildGeneratorMelodicPhrase(SongGeneratorPanel *, ChordBytes, int, int, int);

/* Positions of a chord inside the pattern. */
#define POSITION_FIRST 1
#define POSITION_MIDDLE 2
#define POSITION_LAST 4

/* Generates the melody (notes[0], passed as `notes`) of pattern `index`:
 * for each of its four chords, builds a phrase of as many notes as the
 * chord's melody rhythm plays (BuildGeneratorMelodicPhrase, going on from
 * the last note so far) and places them on the steps of the rhythm, -1 on
 * the others. lowestNote / highestNote follow the notes placed. */
extern "C" void GenerateMelodyPhraseNotes(SongGeneratorPanel *panel, s8 *notes, int index)
{
    GeneratorRhythm rhythms[4];
    PhraseCopy phrases[4];
    int last = -1;
    int i, n, j, step, chord, position;
    GeneratorRhythm *rhythm;

    for (i = 0; i < 4; i++) {
        chord = i + index * 4;
        position = POSITION_MIDDLE;
        if (i == 0)
            position = POSITION_FIRST;
        else if (i == 3)
            position = POSITION_LAST;
        rhythm = &panel->melodyRhythmTable[panel->melodyRhythms[chord]];
        rhythms[i].count = rhythm->count;
        rhythms[i].levels = rhythm->levels;
        rhythms[i].flags = rhythm->flags;
        rhythms[i].steps = rhythm->steps;
        BuildGeneratorMelodicPhrase(panel, *(ChordBytes *)&panel->chords[chord], rhythms[i].count,
                                    last, position);
        phrases[i].noteCount = panel->phraseNoteCount;
        phrases[i].note = panel->phraseNote3555;
        *(PhraseNotes *)phrases[i].notes = *(PhraseNotes *)panel->phraseNotes;
        n = 0;
        for (j = 0; j < 8; j++) {
            step = j + i * 8;
            if (((rhythms[i].steps >> (7 - j)) & 1) && n < rhythms[i].count) {
                last = phrases[i].notes[n];
                n = n + 1;
                notes[step] = last;
                /* lowestNote / highestNote written through byte offsets;
                 * the member stores compile differently. */
                if (last < panel->lowestNote)
                    ((u8 *)panel)[0x351a] = last;
                if (last > panel->highestNote)
                    ((u8 *)panel)[0x351b] = last;
            } else {
                notes[step] = -1;
            }
        }
    }
}
