/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectArrangementSlot ov018_021f6df4_usa_m2c_sweep_sp2p4_natural
#define SetEntryAnimation target_02011960
#define SetAnimationIfChanged target_0200aa6c
#define IsArrangementMode5 target_021f7928
#define PositionSoundPatternCursor target_021f3460
#define IsArrangementMode1 target_021f7940
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"

 SetAnimationIfChanged();
 SetEntryAnimation();
 PositionSoundPatternCursor();
extern u32 target_021a2bf4; /* highlighted slot in ARRANGE_HIGHLIGHTING */
extern u32 target_021a2bfc; /* selected slot */
s32 IsArrangementMode5();
s32 IsArrangementMode1();

/* Moves the slot mark to `slot`: in ARRANGE_HIGHLIGHTING the highlighted
 * slot, otherwise the selected slot (the slot cell widgets[slot] shows frame
 * 1). Outside modes 1 and 5 it also resets the animations of widgetsCE94[8]
 * and [9] and sets bit 2 of their motionFlags. Then places the pattern
 * cursor. IsArrangementMode5 is first called without an argument; `scene`
 * is still in r0. */
void SelectArrangementSlot(ArrangementScene *scene, u32 slot, M2C_UNK cursor) {
    if (IsArrangementMode5() != 0) {
        SetEntryAnimation(&scene->widgets[target_021a2bf4], 0, 0);
        target_021a2bf4 = slot;
        SetEntryAnimation(&scene->widgets[slot], 0, 1);
    } else {
        SetEntryAnimation(&scene->widgets[target_021a2bfc], 0, 0);
        target_021a2bfc = slot;
        SetEntryAnimation(&scene->widgets[slot], 0, 1);
    }
    if ((IsArrangementMode1(scene) == 0) && (IsArrangementMode5(scene) == 0)) {
        SetAnimationIfChanged(scene->widgetsCE94[8].image, 0x8E);
        SetAnimationIfChanged(scene->widgetsCE94[9].image, 0x91);
        scene->widgetsCE94[8].motionFlags = (u8) (scene->widgetsCE94[8].motionFlags | 4);
        scene->widgetsCE94[9].motionFlags = (u8) (scene->widgetsCE94[9].motionFlags | 4);
    }
    PositionSoundPatternCursor(scene, cursor);
}
