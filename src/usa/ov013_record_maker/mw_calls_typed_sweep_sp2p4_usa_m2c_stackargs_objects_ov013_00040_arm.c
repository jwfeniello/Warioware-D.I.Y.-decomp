/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartAnimationAndSetFrame_021e1d04 ov013_021e1d04_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define PlayMotionWithCallback target_0200ee5c
/* NAMES END */
#include "wwdiy/record_home.h"

extern SceneCallback gNoCallback;
void SetSpriteAnimationIndex();
void PlayMotionWithCallback();

/* Runs when the header sprite has slid in (HOME_HANDLER_HEADER_SHOWN):
 * sets its animation state 1 with no callback and shows the header of the
 * current page. */
void StartAnimationAndSetFrame_021e1d04(RecordHome *home) {
    PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 1, gNoCallback);
    SetSpriteAnimationIndex(home->topSprites[HOME_TOP_HEADER].image, (short)(home->page + HOME_HEADER_ANIMATION));
}
