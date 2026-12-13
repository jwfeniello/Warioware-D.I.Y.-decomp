/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneAnimCallbackPos_021df08c ov013_021df08c_usa_linear_blocks
#define PlayMotionWithCallback target_0200ee5c_a539956157
/* NAMES END */
#include "wwdiy/record_home.h"

typedef unsigned int u32;

/* A callback passed by value, as its two words. */
typedef struct { u32 words[2]; } CallbackWords;
extern SceneCallback gRecordHomeHandlers[];
extern void PlayMotionWithCallback(void *, int, CallbackWords);

/* Slides the header sprite in again: its animation state 0 with the
 * callback HOME_HANDLER_HEADER_SHOWN_26, and clears SceneBase.unknown24C5
 * (StartSceneExitAnimation_021df058 sets it). The adjustment is read
 * before the function word, as in the retail code. */
void SetSceneAnimCallbackPos_021df08c(RecordHome *home) {
    u32 adjust = gRecordHomeHandlers[HOME_HANDLER_HEADER_SHOWN_26].adjust;
    u32 function = gRecordHomeHandlers[HOME_HANDLER_HEADER_SHOWN_26].function;
    CallbackWords callback = (CallbackWords){{function, (adjust - SCENE_CALLBACK_ADJUST)}};
    PlayMotionWithCallback(&home->topSprites[HOME_TOP_HEADER], 0, callback);
    home->base.unknown24C5 = 0;
}
