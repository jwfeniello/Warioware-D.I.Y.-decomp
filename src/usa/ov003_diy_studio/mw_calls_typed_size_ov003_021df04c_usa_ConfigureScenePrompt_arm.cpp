/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowLessonFirstMessage ov003_021df04c_usa_ConfigureScenePrompt
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetMessageWindowText target_02043ae4
/* NAMES END */
#include "wwdiy/diy_studio.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gStudioCallbacks[];
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void SetMessageWindowText(u8 *, int);
}

/* Runs once the speech window is open (STUDIO_CALLBACK_LESSON_MESSAGE):
 * shows the "finish Lesson 1" message and gives the window the step that
 * waits for it to be read (STUDIO_CALLBACK_WAIT_MESSAGE). */
extern "C" void ShowLessonFirstMessage(DiyStudio *studio, MenuMask *window) {
  window->done = gNoCallback;
  SceneCallback callback = gStudioCallbacks[STUDIO_CALLBACK_WAIT_MESSAGE];
  callback.adjust -= SCENE_CALLBACK_ADJUST;
  window->step = callback;
  SetMessageWindowText(studio->base.messageWindow,
                             GetMessageString(gMessageBank, STUDIO_MESSAGE(STUDIO_MESSAGE_LESSON_FIRST)));
}
