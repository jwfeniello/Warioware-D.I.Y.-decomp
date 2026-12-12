/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRegionPopupButtons ov019_021fc8a0_usa_m2c_records_members_sweep_sp2p4_natural
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void SetAnimationActive(void *control, s32 active);

/* Picks which toolbar buttons the area popup shows: deactivates controls
 * 9-14, then, when sceneControlC84 is not active and the area's top +
 * bottom is over 128 (centre below y 64), activates 14 (a motion preview is
 * placed) or 11, and sets 10 to motionPreview; otherwise activates 13 or 11
 * and sets 9 to motionPreview. Probably the buttons sit on the other side
 * of the screen from the area. */
void UpdateRegionPopupButtons(MicrogameEditor *editor) {
    SetAnimationActive(&editor->controls2AC8[11], 0);
    SetAnimationActive(&editor->controls2AC8[12], 0);
    SetAnimationActive(&editor->controls2AC8[13], 0);
    SetAnimationActive(&editor->controls2AC8[14], 0);
    SetAnimationActive(&editor->controls2AC8[9], 0);
    SetAnimationActive(&editor->controls2AC8[10], 0);
    /* CONTROL_ENABLED read with shifts (a bit-field read). */
    if ((((u32) (editor->sceneControlC84.inputFlags << 31) >> 31) == 0) && ((s32) (editor->areaTop + editor->areaBottom) > 128)) {
        if (editor->motionPreview != 0) {
            SetAnimationActive(&editor->controls2AC8[14], 1);
        } else {
            SetAnimationActive(&editor->controls2AC8[11], 1);
        }
        SetAnimationActive(&editor->controls2AC8[10], (s32) editor->motionPreview);
        return;
    }
    if (editor->motionPreview != 0) {
        SetAnimationActive(&editor->controls2AC8[13], 1);
    } else {
        SetAnimationActive(&editor->controls2AC8[11], 1);
    }
    SetAnimationActive(&editor->controls2AC8[9], (s32) editor->motionPreview);
}
