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
