/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetArrangementButtonsEnabled ov018_021f75bc_usa_SelectSoundPanelLayout
#define SetSpriteAnimationIndex target_0200aa2c
#define gArrangementCallbacks target_0220a244
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern MemberCallbackRecord gNoCallback; /* empty callback */
void SetSpriteAnimationIndex(u8 *, int);
}

/* Enables or disables the two buttons widgetsA90C[0] and [1]: enabled
 * they get animations 155 / 152 and the scene's table callbacks 21 / 46
 * (0220a244, with 112 subtracted from the `this` adjustment as for all
 * table callbacks) in callback6C; disabled they get animations 157 / 154
 * and the empty callback. SetSoundEditorMode disables them in
 * ARRANGE_BAR_SELECTED. */
extern "C" void SetArrangementButtonsEnabled(ArrangementScene *scene, int enabled) {
  if (enabled) {
    SetSpriteAnimationIndex(scene->widgetsA90C[1].image, 152);
    {
      MemberCallbackRecord p = {gArrangementCallbacks[46].functionAddress,
                                gArrangementCallbacks[46].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)&scene->widgetsA90C[1].callback6C = p;
    }
    SetSpriteAnimationIndex(scene->widgetsA90C[0].image, 155);
    {
      MemberCallbackRecord p = {gArrangementCallbacks[21].functionAddress,
                                gArrangementCallbacks[21].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)&scene->widgetsA90C[0].callback6C = p;
    }
  } else {
    SetSpriteAnimationIndex(scene->widgetsA90C[1].image, 154);
    *(MemberCallbackRecord *)&scene->widgetsA90C[1].callback6C = gNoCallback;
    SetSpriteAnimationIndex(scene->widgetsA90C[0].image, 157);
    *(MemberCallbackRecord *)&scene->widgetsA90C[0].callback6C = gNoCallback;
  }
}
