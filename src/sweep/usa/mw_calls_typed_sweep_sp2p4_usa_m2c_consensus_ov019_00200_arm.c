/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePopupSideArrows ov019_021fc800_usa_m2c_consensus_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef int s32;
#include "wwdiy/microgame_editor.h"

void SetAnimationActive(void *, s32);

/* Activates one pair of popup arrows and deactivates the other: toolbar
 * controls 12 and 10 when sprite 0x1F310 is below y 96, else 11 and 9. */
void UpdatePopupSideArrows(MicrogameEditor *editor) {
    SetAnimationActive(&editor->controls2AC8[11], 0);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetAnimationActive(&editor->controls2AC8[12], 0);
    SetAnimationActive(&editor->controls2AC8[10], 0);
    if ((s32) editor->positionSprite.y > 0x60) {
        SetAnimationActive(&editor->controls2AC8[12], 1);
        SetAnimationActive(&editor->controls2AC8[10], 1);
        return;
    }
    SetAnimationActive(&editor->controls2AC8[11], 1);
    SetAnimationActive(&editor->controls2AC8[9], 1);
}
