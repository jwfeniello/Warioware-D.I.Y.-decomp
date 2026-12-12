/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleArrangementPauseButton ov018_021eeeb4_usa_SetSoundPanelMode
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetPromptTextImmediate target_02039814
#define SetArrangementMode target_021f66a4
#define HideBgLayers_021f43fc target_021f43fc
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    SetPromptTextImmediate(ArrangementScene *, int), SetArrangementMode(ArrangementScene *, int);
void HideBgLayers_021f43fc(ArrangementScene *);
}

/* Probably the pause button of the arrangement scene: shows message
 * 0x170004, gives the button table handler 75, returns to ARRANGE_NORMAL
 * without resetting the playback view, sets bit 2 of the motionFlags of
 * widgetsCE94[8] and [9] and clears their imageF4, and lets the picker's
 * demo phrase play again. */
extern "C" void HandleArrangementPauseButton(ArrangementScene *scene, MusicWidget *button) {
  ActivateButtonAndPlaySound(scene, button, 1, 1, 0);
  SetPromptTextImmediate(scene, GetMessageString(gMessageBank, 0x170004));
  MemberCallbackRecord p = {target_0220a244[75].functionAddress,
                            target_0220a244[75].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)&button->callback6C = p;
  SetArrangementMode(scene, ARRANGE_NORMAL);
  scene->widgetsCE94[8].motionFlags |= 4;
  scene->widgetsCE94[8].imageF4 = 0;
  scene->widgetsCE94[9].motionFlags |= 4;
  scene->widgetsCE94[9].imageF4 = 0;
  HideBgLayers_021f43fc(scene);
  scene->picker.demoPlaying = 1;
}
