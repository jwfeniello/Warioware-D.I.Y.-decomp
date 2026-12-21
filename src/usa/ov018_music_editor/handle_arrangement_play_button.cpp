#include "generated/ov018_sound_panel.h"
#include "wwdiy/music_editor.h"
extern "C" {
extern u8 gMessageBank[];
int GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(ArrangementScene *, MusicWidget *, int, int, int),
    ShowBarTextThenDefault(ArrangementScene *, int), SetArrangementMode(ArrangementScene *, int);
void SetSpriteAnimationIndex(u8 *, int);
}

/* Probably the play button of the arrangement scene: shows message
 * 0x170005, gives the button table handler 20, switches to
 * ARRANGE_PLAYING, clears bit 2 of the motionFlags of widgetsCE94[8] and
 * [9], shows their playing animations (143, 146) and stops the picker's
 * demo phrase. */
extern "C" void HandleArrangementPlayButton(ArrangementScene *scene, MusicWidget *button) {
  ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
  ShowBarTextThenDefault(scene, GetMessageString(gMessageBank, 0x170005));
  MemberCallbackRecord p = {gArrangementCallbacks[20].functionAddress,
                            gArrangementCallbacks[20].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)&button->callback6C = p;
  SetArrangementMode(scene, ARRANGE_PLAYING);
  scene->widgetsCE94[8].motionFlags &= ~4;
  scene->widgetsCE94[9].motionFlags &= ~4;
  SetSpriteAnimationIndex(scene->widgetsCE94[8].image, 143);
  SetSpriteAnimationIndex(scene->widgetsCE94[9].image, 146);
  scene->picker.demoPlaying = 0;
}
