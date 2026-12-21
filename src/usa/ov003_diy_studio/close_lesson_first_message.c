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
