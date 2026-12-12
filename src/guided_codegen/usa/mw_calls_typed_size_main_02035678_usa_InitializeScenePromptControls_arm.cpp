/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeScenePromptControls main_02035678_usa_InitializeScenePromptControls
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define AttachChildToVector_02010eb0 target_02010eb0
#define LoadTwoResources target_0200136c
#define LoadSceneCharResource target_0200aff0
#define DestroySceneWidgetResources target_02035ad4
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadScreenTilemap target_02009380
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlPositionNegY target_0200f350
#define ClearFlagAndRefresh_0200d49c target_0200d49c
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
/* NAMES END */
#include "wwdiy/scene.h"
typedef unsigned char u8;
// OAM attribute 2 of a sprite widget (SceneSprite.attributes).
struct SpriteAttributes {
  unsigned short low : 10, priority : 2, high : 4;
};
// A sprite widget's virtual slot 14 sets it up from a button description
// and the receiver of its callbacks.
struct SpriteControl {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void setup(u8 *description, u8 *receiver);
};
extern "C" {
// data_020c1a88: the resources LoadTwoResources loads; data_020c1a94,
// data_020c1aa4, data_020c1ab4, data_020c1ac0: the character, tilemap,
// palette and texture files of the prompt; data_020c173c ... data_020c16fc:
// the descriptions of prompt buttons 0-6.
extern u8 target_020c1a88[], target_020c1a94[], target_020c1aa4[],
    target_020c1ab4[], target_020c1ac0[], target_020c173c[],
    target_020c177c[], target_020c17bc[], target_020c17fc[], target_020c167c[],
    target_020c16bc[], target_020c16fc[];
extern SceneCallback gSceneNoCallback;
void DestroySceneWidgetResources(SceneBase *), LoadTwoResources(u8 *),
    ResetScreenSettings(ScreenSettings *), ApplyDisplaySettings(ScreenSettings *),
    LoadSceneCharResource(int, u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int),
    SetSpriteAnimParams(SceneSprite *, int, int, int),
    SetControlVisibility(void *, int),
    SetControlPositionAndRefresh(SceneWidget *, int, int),
    SetControlPositionNegY(SceneWidget *, int, int, u8 *, SceneCallback),
    ClearFlagAndRefresh_0200d49c(u8 *),
    AttachChildToVector_02010eb0(SceneList *, SceneSprite *);
void *LoadAndRegisterPaletteFile(int *, u8 *, int),
    *LoadAndRegisterTextureFile(int *, u8 *, int);
}
// The scene as a C++ class: the control at 0x38 is its second base, so a
// static_cast to it gives the receiver (null stays null), as the retail
// code computes it.
struct SceneBytes {
  u8 bytes[0x38];
};
struct SceneControlBase {
  u8 flags;
};
struct SceneClass : SceneBytes, SceneControlBase {};
#define RECEIVER(scene)   ((u8 *)static_cast<SceneControlBase *>((SceneClass *)(scene)))
#define PRIORITY(button) (((SpriteAttributes *)&(button).attributes)->priority)
#define SPRITE_FILES(scene) (scene)->sprites.palette, (scene)->sprites.characters

// Sets up the prompt window and the message bar: frees what was loaded,
// resets both screens (keeping their `busy` flags), loads the prompt's
// characters for both engines, the bar's frame tilemap and the button
// sprites, sets up the seven prompt buttons (hidden, OAM priority 3 except
// button 4), the BG scroll widget, and attaches the buttons to the hidden
// prompt list.
extern "C" void InitializeScenePromptControls(SceneBase *scene) {
  DestroySceneWidgetResources(scene);
  LoadTwoResources(target_020c1a88);
  int mainBusy = gScreens[SCREEN_MAIN].busy;
  int subBusy = gScreens[SCREEN_SUB].busy;
  ResetScreenSettings(gScreens);
  gScreens[SCREEN_MAIN].busy = mainBusy;
  gScreens[SCREEN_SUB].busy = subBusy;
  ApplyDisplaySettings(gScreens);
  LoadSceneCharResource(GRAPHICS_MAIN_ENGINE, target_020c1a94, 0, 1);
  LoadSceneCharResource(GRAPHICS_SUB_ENGINE, target_020c1a94, 0, 1);
  LoadScreenTilemap(scene->barTilemap, target_020c1aa4, 0, 0);
  scene->sprites.files[0] =
      LoadAndRegisterPaletteFile(&scene->sprites.palette, target_020c1ab4, 0);
  scene->sprites.files[1] =
      LoadAndRegisterTextureFile(&scene->sprites.characters, target_020c1ac0, 0);
  SetSpriteAnimParams(&scene->promptButtons[0], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[0])->setup(target_020c173c, RECEIVER(scene));
  PRIORITY(scene->promptButtons[0]) = 3;
  SetControlVisibility(&scene->promptButtons[0], 0);
  SetSpriteAnimParams(&scene->promptButtons[1], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[1])->setup(target_020c177c, RECEIVER(scene));
  PRIORITY(scene->promptButtons[1]) = 3;
  SetControlVisibility(&scene->promptButtons[1], 0);
  SetSpriteAnimParams(&scene->promptButtons[2], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[2])->setup(target_020c17bc, RECEIVER(scene));
  PRIORITY(scene->promptButtons[2]) = 3;
  SetControlVisibility(&scene->promptButtons[2], 0);
  SetSpriteAnimParams(&scene->promptButtons[3], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[3])->setup(target_020c17fc, RECEIVER(scene));
  PRIORITY(scene->promptButtons[3]) = 3;
  SetControlVisibility(&scene->promptButtons[3], 0);
  SetSpriteAnimParams(&scene->promptButtons[4], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[4])->setup(target_020c167c, RECEIVER(scene));
  SetControlVisibility(&scene->promptButtons[4], 0);
  SetSpriteAnimParams(&scene->promptButtons[5], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[5])->setup(target_020c16bc, RECEIVER(scene));
  PRIORITY(scene->promptButtons[5]) = 3;
  SetControlVisibility(&scene->promptButtons[5], 0);
  SetSpriteAnimParams(&scene->promptButtons[6], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[6])->setup(target_020c16fc, RECEIVER(scene));
  PRIORITY(scene->promptButtons[6]) = 3;
  SetControlVisibility(&scene->promptButtons[6], 0);
  SetControlPositionAndRefresh(&scene->widgets[0], 0, 0);
  SetControlPositionNegY(&scene->widgets[0], 32, 8, RECEIVER(scene), gSceneNoCallback);
  scene->widgets[0].step = gSceneSteps[SCENE_STEP_BG_SCROLL_C4];
  ClearFlagAndRefresh_0200d49c(scene->widgets[0].motion);
  scene->widgets[0].flags |= SCENE_CONTROL_LOCKED;
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[0]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[1]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[2]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[3]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[4]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[5]);
  AttachChildToVector_02010eb0(&scene->promptList, &scene->promptButtons[6]);
  scene->promptList.receiver = RECEIVER(scene);
  SetControlVisibility(&scene->promptList, 0);
  scene->promptList.flag21 = 1;
}
