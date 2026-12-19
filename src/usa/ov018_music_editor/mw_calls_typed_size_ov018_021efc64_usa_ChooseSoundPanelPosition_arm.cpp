/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseSoundPanelPosition ov018_021efc64_usa_ChooseSoundPanelCallback
#define StartDisplayFade target_02012198
#define SetBgLayersVisibility_021f4430 target_021f4430
#define ShowButtonStateAndPlaySound target_02037bd4
#define gArrangementCallbacks target_0220a244
/* NAMES END */

#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 target_021a2b75; /* probably the track copy mode */
extern u8 target_021a2b6b;
extern int target_021a2be4; /* pattern to copy a track from, or -1 */
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    StartDisplayFade(u8 *, int, int, int, int),
    SetBgLayersVisibility_021f4430(ArrangementScene *, int);
}

/* Callback of the scene's list control, set from entry `index` of the
 * callback table. */
#define SET_LIST_CALLBACK(scene, index)                                        \
  {                                                                            \
    MemberCallbackRecord p = {gArrangementCallbacks[index].functionAddress,          \
                              gArrangementCallbacks[index].encodedThisAdjustment -   \
                                  112};                                        \
    *(MemberCallbackRecord *)&((MusicListControl *)(scene)->listControl)       \
         ->callback = p;                                                       \
  }

/* Button handler: shows the list control and picks its handler. In the
 * track copy mode (target_021a2b75) it shows the control again with table
 * handler 15, clears bit 7 of listA834's flags, calls
 * SetBgLayersVisibility_021f4430(16) and clears the copy source
 * (target_021a2be4 = -1). While another record's song is shown
 * (otherSongShown) the handler is 50; otherwise it is 62 and
 * target_021a2b6b is set. */
extern "C" void ChooseSoundPanelPosition(ArrangementScene *scene, MusicWidget *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  StartDisplayFade(scene->listControl, 2, 16, 1, 1);
  if (target_021a2b75) {
    StartDisplayFade(scene->listControl, 2, 16, 1, 1);
    SET_LIST_CALLBACK(scene, 15);
    scene->listA834.flags &= ~0x80;
    SetBgLayersVisibility_021f4430(scene, 16);
    target_021a2be4 = -1;
  } else if (scene->otherSongShown) {
    SET_LIST_CALLBACK(scene, 50);
  } else {
    SET_LIST_CALLBACK(scene, 62);
    target_021a2b6b = 1;
  }
}
