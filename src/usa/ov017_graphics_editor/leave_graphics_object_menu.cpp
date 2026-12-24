#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_display.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
extern u8 gSound[]; /* passed to StopMusic */
void PlayMotionWithCallback(void *, int, MemberCallbackRecord),
    SlideObjectNameLabel(GraphicsObjectMenu *, int);
}

#define CALLBACK_LEAVE_SCENE 59 /* MarkField10Dirty_021fd0d4: SetSceneDirtyFlag */

/* Leaves the object screen (the exit button, through InitGraphicsToolScene):
 * turns on the object name labels, clears the callbacks of the frame panel
 * and the cost display, starts the screen fade with
 * MarkField10Dirty_021fd0d4 (which leaves the scene) at its end and calls
 * StopMusic(020ca010, 16), probably fading the music out. */
extern "C" void LeaveGraphicsObjectMenu(GraphicsObjectMenu *menu) {
  SlideObjectNameLabel(menu, 1);
  PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
  PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
  StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {gObjectMenuCallbacks[CALLBACK_LEAVE_SCENE].functionAddress,
                              gObjectMenuCallbacks[CALLBACK_LEAVE_SCENE].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->fadeCallback = p;
  }
  StopMusic(gSound, 16);
}
