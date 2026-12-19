/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JimmyTStage_OnLost ov022_021e9e08_usa_m2c_sweep_sp2p4_natural_s
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define gPlayMaxLives target_021a2c44
/* NAMES END */
#include "wwdiy/jimmy_t_stage.h"

void SetSpriteAnimationIndex();
void SetControlVisibility();

/* Hook onLost: shows the notes and lets the one of the lost life flip over
 * and vanish. `lives` has already been lowered, so it is the index of the
 * last note. */
void JimmyTStage_OnLost(JimmyTStage *stage) {
    int visible;
    int i;
    StageSprite *note;

    i = 0;
    do {
        if (i < gPlayMaxLives) {
            visible = 1;
        } else {
            visible = 0;
        }
        SetControlVisibility(&stage->lifeNotes[i], visible);
        i += 1;
    } while (i < JIMMY_NOTES);
    note = &stage->lifeNotes[stage->play.lives];
    SetSpriteAnimationIndex(&note->image, JIMMY_SEQUENCE_NOTE_LOST);
}
