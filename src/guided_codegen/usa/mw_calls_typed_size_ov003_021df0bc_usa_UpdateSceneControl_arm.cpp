/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForLessonFirstMessage ov003_021df0bc_usa_UpdateSceneControl
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define StartMaskTransition target_020463c0
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gStudioCallbacks[];
void SetControlVisibility(void *, int), StartMaskTransition(MenuMask *, int, int, int);
}

/* The bits of the message window's state byte, read with shifts as in the
 * matched code. */
#define TEXT_STATE(studio) ((studio)->base.messageWindow[STUDIO_TEXT_STATE_OFFSET])

/* The speech window's step while the "finish Lesson 1" message is shown
 * (STUDIO_CALLBACK_WAIT_MESSAGE): shows the more-text sprite while there
 * is more text, and once the message is read closes the speech window,
 * which then runs STUDIO_CALLBACK_MESSAGE_CLOSED, and ends the step. */
extern "C" void WaitForLessonFirstMessage(DiyStudio *studio, MenuMask *window) {
  SetControlVisibility(&studio->infoSprites[STUDIO_INFO_TEXT_MORE],
                       ((unsigned)TEXT_STATE(studio) << 28) >> 31); /* STUDIO_TEXT_MORE */
  if (((unsigned)TEXT_STATE(studio) << 29) >> 31) { /* STUDIO_TEXT_DONE */
    StartMaskTransition(&studio->speech, STUDIO_SPEECH_CLOSE, 16, -1);
    SceneCallback callback = gStudioCallbacks[STUDIO_CALLBACK_MESSAGE_CLOSED];
    callback.adjust -= SCENE_CALLBACK_ADJUST;
    studio->speech.done = callback;
    window->step = gNoCallback;
  }
}
