typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
extern "C" {
extern u8 gSaveManagerHigh[];
int HasBackgroundPixels(u8 *game), IsObjectSlotUsed(u8 *game, int object),
    IsMakerObjectLocked(MicrogameMaker *scene, int object), IsObjectRuleSlotUsed(u8 *game, int object, int);
void SetEntryAnimation(void *button, int animation, int frame), SetControlVisibility(void *control, int visible);
}

/* Redraws the art buttons: the background button shows whether the
 * background is drawn; each object button shows a made object, an empty
 * one, or a locked empty one, which also takes no input
 * (IsMakerObjectLocked is the object's lock test); the AI marks show for
 * the objects with AI. */
extern "C" void RefreshMakerArtButtons(MicrogameMaker *scene) {
  int i;
  u8 **game = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  SetEntryAnimation(&scene->artButtons[ART_BUTTON_BACKGROUND], !HasBackgroundPixels(*game), 0);
  for (i = 0; i < MAKER_OBJECTS; i++) {
    if (IsObjectSlotUsed(*game, i)) {
      MakerWidget *button = &scene->artButtons[i + 1];
      SetEntryAnimation(button, ART_MADE, 0);
      button->flags &= ~MAKER_LOCKED;
    } else if (!IsMakerObjectLocked(scene, i)) {
      MakerWidget *button = &scene->artButtons[i + 1];
      SetEntryAnimation(button, ART_EMPTY, 0);
      button->flags &= ~MAKER_LOCKED;
    } else {
      MakerWidget *button = &scene->artButtons[i + 1];
      SetEntryAnimation(button, ART_LOCKED, 0);
      button->flags |= MAKER_LOCKED;
    }
    SetControlVisibility(&scene->artButtons[ART_BUTTON_AI_MARK + i], IsObjectRuleSlotUsed(*game, i, 0));
  }
}
