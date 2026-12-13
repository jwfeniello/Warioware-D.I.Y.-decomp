/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowControlsAndClearCallback ov012_021e6b04_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern SceneCallback gNoCallback;
void SetControlVisibility(void *, s32);

/* Animation end callback: shows art buttons 0 and 33 again, unlocks the
 * scene's input and clears the control's callback. */
void ShowControlsAndClearCallback(MicrogameMaker *scene, MakerList *control) {
    SetControlVisibility(&scene->artButtons[ART_BUTTON_BACKGROUND], 1);
    SetControlVisibility(&scene->artButtons[33], 1);
    scene->base.control.flags = (u8) (scene->base.control.flags & ~MAKER_LOCKED);
    control->done = gNoCallback;
}
