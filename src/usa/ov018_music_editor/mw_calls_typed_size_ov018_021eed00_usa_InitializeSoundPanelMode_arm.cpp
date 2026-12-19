/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleArrangementStopButton ov018_021eed00_usa_InitializeSoundPanelMode
#define SetSpriteAnimationIndex target_0200aa2c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetPromptTextImmediate target_02039814
#define SetEntryAnimation target_02011960
#define ResetArrangementPlaybackView target_021f5fec
#define SelectArrangementSlot target_021f6df4
#define SetArrangementMode target_021f66a4
#define HideBgLayers_021f43fc target_021f43fc
#define gArrangementCallbacks target_0220a244
/* NAMES END */
#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    SetPromptTextImmediate(ArrangementScene *, int), SetEntryAnimation(MusicWidget *, int, int),
    ResetArrangementPlaybackView(ArrangementScene *), SelectArrangementSlot(ArrangementScene *, int, int),
    SetArrangementMode(ArrangementScene *, int), SetSpriteAnimationIndex(u8 *, int),
    HideBgLayers_021f43fc(ArrangementScene *);
}

/* Probably the stop button of the arrangement scene: shows message
 * 0x170009, sets widgetsA90C[1] to animation 2 with table handler 36,
 * resets the playback view, selects slot 0, returns to ARRANGE_NORMAL,
 * shows the stopped animations (142, 145) on widgetsCE94[8] and [9] with
 * bit 2 of their motionFlags set, and lets the picker's demo phrase play
 * again. */
extern "C" void HandleArrangementStopButton(ArrangementScene *scene, MusicWidget *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  SetPromptTextImmediate(scene, GetMessageString(gMessageBank, 0x170009));
  SetEntryAnimation(&scene->widgetsA90C[1], 2, 0);
  {
    MemberCallbackRecord p = {gArrangementCallbacks[36].functionAddress,
                              gArrangementCallbacks[36].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)&scene->widgetsA90C[1].callback6C = p;
  }
  ResetArrangementPlaybackView(scene);
  SelectArrangementSlot(scene, 0, 0);
  SetArrangementMode(scene, ARRANGE_NORMAL);
  SetSpriteAnimationIndex(scene->widgetsCE94[8].image, 142);
  SetSpriteAnimationIndex(scene->widgetsCE94[9].image, 145);
  scene->widgetsCE94[8].motionFlags |= 4;
  scene->widgetsCE94[9].motionFlags |= 4;
  HideBgLayers_021f43fc(scene);
  scene->picker.demoPlaying = 1;
}
