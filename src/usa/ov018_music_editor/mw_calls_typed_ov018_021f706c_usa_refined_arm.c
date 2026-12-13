/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTrackNoteIndicator ov018_021f706c_usa_refined
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

void SetControlVisibility(void *, int);
extern int target_021a2c0c; /* track copied in the track copy mode */
extern u8 target_021a2b75;  /* probably the track copy mode */

#define NOTE_INDICATOR 11
#define INDICATOR(scene, track) (&(scene)->widgetsCE94[(track) + NOTE_INDICATOR])

/* Places or hides the note indicator widgetsCE94[11 + track] of the beat
 * strip at x `x` (from UpdateScrollingScoreNotes; 0 or less hides it).
 * It is hidden for every track but pickerTrack while gridFlags[0] and [2]
 * are set, for every track but the copied one in the track copy mode, and
 * in ARRANGE_BAR_SELECTED. Otherwise it moves only while playing, in
 * ARRANGE_HIGHLIGHTING, when `anyFlagged` is set or gridFlags[3] is set;
 * else it is hidden. */
void UpdateTrackNoteIndicator(ArrangementScene *scene, int track, int x, int anyFlagged) {
    int show;
    int mode;

    if ((scene->gridFlags[0] != 0) && (scene->gridFlags[2] != 0) && (track != scene->pickerTrack)) {
        SetControlVisibility(INDICATOR(scene, track), 0);
        return;
    }
    if ((target_021a2b75 != 0) && (track != target_021a2c0c)) {
        SetControlVisibility(INDICATOR(scene, track), 0);
        return;
    }
    if (x > 0) {
        mode = scene->mode;
        if (mode != ARRANGE_BAR_SELECTED) {
            show = 0;
            if (mode == ARRANGE_PLAYING) {
                show = 1;
            }
            if (mode == ARRANGE_HIGHLIGHTING) {
                show = 1;
            }
            if (anyFlagged != 0) {
                show = 1;
            }
            if (scene->gridFlags[3] != 0) {
                show = 1;
            }
            if (show != 0) {
                scene->widgetsCE94[track + NOTE_INDICATOR].x = (short) x;
                return;
            }
            SetControlVisibility(INDICATOR(scene, track), 0);
            return;
        }
    }
    SetControlVisibility(INDICATOR(scene, track), 0);
}
