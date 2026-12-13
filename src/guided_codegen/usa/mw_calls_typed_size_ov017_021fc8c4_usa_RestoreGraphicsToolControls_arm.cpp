/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LeaveGraphicsObjectMenu ov017_021fc8c4_usa_RestoreGraphicsToolControls
#define ResetMenuSoundState target_02005f8c
#define gNoCallback target_020bfc00
#define PlayMotionWithCallback target_0200ee5c
#define gSound target_020ca010
#define SetObjectNameLabelsActive target_021fefa4
#define StartDisplayFade target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
extern u8 gSound[]; /* passed to ResetMenuSoundState */
void PlayMotionWithCallback(void *, int, MemberCallbackRecord), SetObjectNameLabelsActive(GraphicsObjectMenu *, int),
    StartDisplayFade(void *, int, int, int, int), ResetMenuSoundState(u8 *, int);
}

#define CALLBACK_LEAVE_SCENE 59 /* MarkField10Dirty_021fd0d4: SetSceneDirtyFlag */

/* Leaves the object screen (the exit button, through InitGraphicsToolScene):
 * turns on the object name labels, clears the callbacks of the frame panel
 * and the cost display, starts the screen fade with
 * MarkField10Dirty_021fd0d4 (which leaves the scene) at its end and calls
 * ResetMenuSoundState(020ca010, 16), probably fading the music out. */
extern "C" void LeaveGraphicsObjectMenu(GraphicsObjectMenu *menu) {
  SetObjectNameLabelsActive(menu, 1);
  PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
  PlayMotionWithCallback(&menu->costList, 0, gNoCallback);
  StartDisplayFade(menu->fadeControl, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_02205524[CALLBACK_LEAVE_SCENE].functionAddress,
                              target_02205524[CALLBACK_LEAVE_SCENE].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&menu->fadeCallback = p;
  }
  ResetMenuSoundState(gSound, 16);
}
