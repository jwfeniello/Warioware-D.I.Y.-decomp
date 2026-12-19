/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerSlotScreen ov008_021e0500_usa_OpenRecordSlotScreen
#define SetControlVisibility target_0200ea20
#define LoadScreenTilemap target_02009380
#define PlaySoundIfEnabled target_02005b84
#define gSaveManager target_021a2d24
#define str_Menu_Studio target_021e63a4
#define OpenMakerSlotScreen_data_021e5700 target_021e5700
#define OpenMakerSlotScreen_data_021e56dc target_021e56dc
#define gNoCallback target_020bfc00
#define LoadWholeCreation target_0202be60
#define AdoptMakerSlotCreations target_021e3578
#define SetRomDirectory target_0200136c
#define StartDisplayFade target_02012198
#define StartMotionDelay target_0200f274
#define IsSaveFlag2Clear target_02039df4
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[];
extern char str_Menu_Studio[];  /* "Menu/Studio" */
/* Per kind, the slot screen's backgrounds: main BG0 (StudioG/R/M...) and
 * sub BG0. */
extern char *OpenMakerSlotScreen_data_021e5700[], *OpenMakerSlotScreen_data_021e56dc[];
extern SceneCallback gNoCallback;
void LoadWholeCreation(u8 *, u8 *, int, int, int), AdoptMakerSlotCreations(MakerMatic *),
    SetRomDirectory(char *), LoadScreenTilemap(BgLayer *, char *, int, int),
    SetControlVisibility(void *, int), StartDisplayFade(SceneFade *, int, int, int, int),
    PlaySoundIfEnabled(u8 *, int), StartMotionDelay(SceneList *, int);
int IsSaveFlag2Clear();
}
#define MAKERMATIC_SOUND_SLOTS_OPEN 200    /* PlaySoundIfEnabled on sounds[0] */
#define MAKERMATIC_SLOTS_OPEN_FRAMES 60

/* Runs when the category screen has faded out (MAKERMATIC_CB_OPEN_SLOTS):
 * loads the kind's two slots, makes their creations this save's, sets the
 * kind's backgrounds, shows the slot screen's empty list and hides the
 * rest, fades in, and runs the scene's control for 60 frames with
 * StepMakerSlotTitle as its step and ActivateRecordSlotSelection
 * at the end. */
extern "C" void OpenMakerSlotScreen(MakerMatic *scene) {
  for (int i = 0; i < MAKERMATIC_SLOTS; i++)
    LoadWholeCreation(gSaveManager, scene->slotData[i],
                    gMakerMaticKind, MAKERMATIC_SAVE_GROUP, i);
  AdoptMakerSlotCreations(scene);
  SetRomDirectory(str_Menu_Studio);
  LoadScreenTilemap(gBgLayers, OpenMakerSlotScreen_data_021e5700[gMakerMaticKind], 0, 0);
  LoadScreenTilemap(&gSubBg0, OpenMakerSlotScreen_data_021e56dc[gMakerMaticKind], 0, 0);
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  SetControlVisibility(&scene->categoryList, 0);
  SetControlVisibility(&scene->list23714, 1);
  scene->list23714.timer = 0;
  SetControlVisibility(&scene->slotButtonList, 0);
  SetControlVisibility(&scene->slotList, 0);
  SetControlVisibility(&scene->lengthList, 0);
  SetControlVisibility(&scene->shortList, 0);
  SetControlVisibility(&scene->longList, 0);
  SetControlVisibility(&scene->patternList, 0);
  SetControlVisibility(&scene->comicList, 0);
  StartDisplayFade(&scene->fade, SCENE_FADE_IN, 16, 1, 1);
  scene->fade.done = gNoCallback;
  if (IsSaveFlag2Clear())
    PlaySoundIfEnabled(scene->sounds[0], MAKERMATIC_SOUND_SLOTS_OPEN);
  scene->base.control.timer = 0;
  StartMotionDelay(&scene->base.control, MAKERMATIC_SLOTS_OPEN_FRAMES);
  MAKERMATIC_SET_CALLBACK(scene->base.control.done, MAKERMATIC_CB_SLOTS_OPENED);
  MAKERMATIC_SET_CALLBACK(scene->base.control.step, MAKERMATIC_CB_SLOTS_STEP);
}
