typedef unsigned char u8;
#include "wwdiy/display.h"
#include "wwdiy/music_editor.h"

extern "C" {
extern int gMusicEditPatternIndex, gMusicEditTrack;
void SetControlVisibility(MusicWidget *, int visible);
void SetSpriteAnimationIndex(u8 *image, short animation);
}

#define RHYTHM_TRACK MUSIC_MELODIC_TRACKS
#define NOTE_ANIMATION(track) ((track) + 0x100)
#define DRUM_ANIMATION(drum) ((drum) + 0x98)
#define SCORE_ORIGIN_X 120
#define SCORE_HALF_WIDTH 96 /* a note further than this from the middle is hidden */
#define SCORE_BASE_Y 72     /* where note 0 lies */
#define NOTE_HEIGHT 6
#define DRUM_HEIGHT 11
#define IS_VISIBLE(widget) (((DisplayFlags *)&(widget)->flags)->visible)

#pragma always_inline on
static inline signed char *GetReferenceNotes(NoteEditor *editor, int pattern, int track) {
    return editor->referencePatterns[pattern].notes[track];
}
static inline signed char *GetReferenceDrums(NoteEditor *editor, int pattern, int row) {
    return editor->referencePatterns[pattern].drums[row];
}
/* The position of the note sprite at a byte offset. The offset goes in by
 * reference: retail multiplies it out once and adds it to several bases. */
static inline short &NoteX(NoteEditor *editor, const int &offset) {
    return ((NoteEditor *)((u8 *)editor + offset))->widgets175BC[0].x;
}
static inline short &NoteY(NoteEditor *editor, const int &offset) {
    return ((NoteEditor *)((u8 *)editor + offset))->widgets175BC[0].y;
}

/* Shows a sprite per step of the edited track, taken from the editor's own
 * song (referencePatterns) rather than gMusicEditSong: hidden where the step
 * has no note. Visible sprites are also given the track's animation (or the
 * drum's, from drum row 0), placed at the note's height and hidden when they
 * lie more than 96 pixels from the score's scroll position. */
extern "C" void RefreshReferenceNoteSprites(NoteEditor *editor) {
    int scroll = editor->noteSpriteList.x - SCORE_ORIGIN_X;
    if (gMusicEditTrack != RHYTHM_TRACK) {
        for (int step = 0; step < MUSIC_STEPS; ++step) {
            int note = GetReferenceNotes(editor, gMusicEditPatternIndex, gMusicEditTrack)[step];
            MusicWidget *widget = &editor->widgets175BC[step];
            SetControlVisibility(widget, note != MUSIC_NO_NOTE);
            if (IS_VISIBLE(widget)) {
                SetSpriteAnimationIndex(widget->image, NOTE_ANIMATION(gMusicEditTrack));
                editor->widgets175BC[step].y = -note * NOTE_HEIGHT + SCORE_BASE_Y;
                if (scroll + editor->widgets175BC[step].x < -SCORE_HALF_WIDTH)
                    SetControlVisibility(widget, 0);
                if (scroll + editor->widgets175BC[step].x > SCORE_HALF_WIDTH)
                    SetControlVisibility(widget, 0);
            }
        }
    } else {
        /* Declared in this order to get retail's registers. */
        int note;
        MusicWidget *widget;
        int step;
        for (step = 0; step < MUSIC_STEPS; ++step) {
            note = GetReferenceDrums(editor, gMusicEditPatternIndex, 0)[step];
            widget = &editor->widgets175BC[step];
            SetControlVisibility(widget, note != MUSIC_NO_NOTE);
            if (IS_VISIBLE(widget)) {
                int offset = step * (int)sizeof(MusicWidget);
                MusicWidget *drum = (MusicWidget *)((u8 *)editor->widgets175BC + offset);
                SetSpriteAnimationIndex(drum->image, DRUM_ANIMATION(note));
                drum->imageF4 = 0;
                NoteY(editor, offset) = -note * DRUM_HEIGHT + SCORE_BASE_Y;
                if (scroll + NoteX(editor, offset) < -SCORE_HALF_WIDTH)
                    SetControlVisibility(widget, 0);
                if (scroll + NoteX(editor, offset) > SCORE_HALF_WIDTH)
                    SetControlVisibility(widget, 0);
            }
        }
    }
}
