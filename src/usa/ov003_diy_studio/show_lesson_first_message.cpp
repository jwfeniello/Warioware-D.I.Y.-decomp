#include "wwdiy/diy_studio.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
typedef unsigned char u8;
extern "C" {
extern SceneCallback gNoCallback;
extern SceneCallback gStudioCallbacks[];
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
