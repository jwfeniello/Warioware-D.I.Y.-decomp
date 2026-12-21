#include "wwdiy/makermatic.h"

typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
extern u8 gTouchInput[];
int WasTouchPressed(void *);
void PlaySoundEffect(u8 *, int);
const char *GetMessageString(u8 *, int);
void MoveDisplayObjectToObject(MakerMaticSprite *, MakerMaticSprite *, int, int);
void RestartHelpText(SceneHelpText *);
void StartMakerSlotScreen(MakerMatic *);
}

#define SOUND_SELECT 14

/* Press handler of the three category buttons (game, record, comic): when
 * the kind changes, slides the cursor onto the button and shows the kind's
 * help text ("You can create games with the Game MakerMatic! Get
 * making!"). */
extern "C" void SelectMakerMaticKind(MakerMatic *scene, MakerMaticSprite *button) {
  int kind = button->id;
  if (gMakerMaticKind != kind) {
    gMakerMaticKind = kind;
    MoveDisplayObjectToObject(&scene->categories[MAKERMATIC_CATEGORY_CURSOR], &scene->categories[kind], 8, 4);
    scene->categories[MAKERMATIC_CATEGORY_CURSOR].active = 0;
    PlaySoundEffect(scene->sounds[0], SOUND_SELECT);
    SCENE_HELP_TEXT(&scene->base)->text = GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_CATEGORY);
    RestartHelpText(SCENE_HELP_TEXT(&scene->base));
    SCENE_HELP_TEXT(&scene->base)->changed = 1;
  }
}

/* The slot screen's step while its title is shown: after 16 ticks of the
 * scene's timer a touch starts the slot selection. */
extern "C" void StepMakerSlotTitle(MakerMatic *scene) {
  if (scene->base.control.timer > 0x10000) {
    if (WasTouchPressed(gTouchInput))
      StartMakerSlotScreen(scene);
  }
}
