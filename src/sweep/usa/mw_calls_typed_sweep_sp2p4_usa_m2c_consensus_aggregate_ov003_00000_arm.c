/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseLessonFirstMessage ov003_021df15c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define ShowStudioOptionMessage target_021df3c0
/* NAMES END */
#include "wwdiy/diy_studio.h"

extern SceneCallback gNoCallback;
void ShowStudioOptionMessage(DiyStudio *studio);

/* Runs when the speech window has closed after the "finish Lesson 1"
 * message (STUDIO_CALLBACK_MESSAGE_CLOSED): clears the window's callback,
 * unlocks the scene's input and shows the selected option's message. */
void CloseLessonFirstMessage(DiyStudio *studio, MenuMask *window) {
    window->done = gNoCallback;
    studio->base.control.flags = (unsigned char)(studio->base.control.flags & ~SCENE_CONTROL_LOCKED);
    ShowStudioOptionMessage(studio);
}
