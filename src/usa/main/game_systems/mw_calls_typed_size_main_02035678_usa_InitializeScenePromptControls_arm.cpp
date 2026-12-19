/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializeScenePromptControls main_02035678_usa_InitializeScenePromptControls
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimParams target_020118bc
#define AddDisplayChild target_02010eb0
#define SetRomDirectory target_0200136c
#define LoadObjCharFile target_0200aff0
#define gPromptButton1Layout target_020c177c
#define gPromptButton2Layout target_020c17bc
#define gPromptButton3Layout target_020c17fc
#define gPromptButton4Layout target_020c167c
#define gPromptButton5Layout target_020c16bc
#define DestroySceneWidgetResources target_02035ad4
#define ResetScreenSettings target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadScreenTilemap target_02009380
#define PlaceDisplayObject target_0200ef44
#define MoveUpThen target_0200f350
#define JumpMotionToEnd target_0200d49c
#define LoadCellBankFile target_0200b288
#define LoadAnimationBankFile target_0200b360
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
// str_Menu_Misc_020c1a88: the resources SetRomDirectory loads; str_MBaseO_NCGR_P,
// str_MBaseBoard_NSCR, str_MBase_NCER, str_MBase_NANR: the character, tilemap,
// palette and texture files of the prompt; gPromptButton0Layout ... gPromptButton6Layout:
// the descriptions of prompt buttons 0-6.
extern u8 target_020c1a88[], target_020c1a94[], target_020c1aa4[],
    target_020c1ab4[], target_020c1ac0[], target_020c173c[],
    gPromptButton1Layout[], gPromptButton2Layout[], gPromptButton3Layout[], gPromptButton4Layout[],
    gPromptButton5Layout[], target_020c16fc[];
extern SceneCallback gSceneNoCallback;
void DestroySceneWidgetResources(SceneBase *), SetRomDirectory(u8 *),
    ResetScreenSettings(ScreenSettings *), ApplyDisplaySettings(ScreenSettings *),
    LoadObjCharFile(int, u8 *, int, int),
    LoadScreenTilemap(u8 *, u8 *, int, int),
    SetSpriteAnimParams(SceneSprite *, int, int, int),
    SetControlVisibility(void *, int),
    PlaceDisplayObject(SceneWidget *, int, int),
    MoveUpThen(SceneWidget *, int, int, u8 *, SceneCallback),
    JumpMotionToEnd(u8 *),
    AddDisplayChild(SceneList *, SceneSprite *);
void *LoadCellBankFile(int *, u8 *, int),
    *LoadAnimationBankFile(int *, u8 *, int);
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
#define SPRITE_FILES(scene) (scene)->sprites.cells, (scene)->sprites.animations

// Sets up the prompt window and the message bar: frees what was loaded,
// resets both screens (keeping their `busy` flags), loads the prompt's
// characters for both engines, the bar's frame tilemap and the button
// sprites, sets up the seven prompt buttons (hidden, OAM priority 3 except
// button 4), the BG scroll widget, and attaches the buttons to the hidden
// prompt list.
extern "C" void InitializeScenePromptControls(SceneBase *scene) {
  DestroySceneWidgetResources(scene);
  SetRomDirectory(target_020c1a88);
  int mainBusy = gScreens[SCREEN_MAIN].busy;
  int subBusy = gScreens[SCREEN_SUB].busy;
  ResetScreenSettings(gScreens);
  gScreens[SCREEN_MAIN].busy = mainBusy;
  gScreens[SCREEN_SUB].busy = subBusy;
  ApplyDisplaySettings(gScreens);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, target_020c1a94, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, target_020c1a94, 0, 1);
  LoadScreenTilemap(scene->barTilemap, target_020c1aa4, 0, 0);
  scene->sprites.files[0] =
      LoadCellBankFile(&scene->sprites.cells, target_020c1ab4, 0);
  scene->sprites.files[1] =
      LoadAnimationBankFile(&scene->sprites.animations, target_020c1ac0, 0);
  SetSpriteAnimParams(&scene->promptButtons[0], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[0])->setup(target_020c173c, RECEIVER(scene));
  PRIORITY(scene->promptButtons[0]) = 3;
  SetControlVisibility(&scene->promptButtons[0], 0);
  SetSpriteAnimParams(&scene->promptButtons[1], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[1])->setup(gPromptButton1Layout, RECEIVER(scene));
  PRIORITY(scene->promptButtons[1]) = 3;
  SetControlVisibility(&scene->promptButtons[1], 0);
  SetSpriteAnimParams(&scene->promptButtons[2], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[2])->setup(gPromptButton2Layout, RECEIVER(scene));
  PRIORITY(scene->promptButtons[2]) = 3;
  SetControlVisibility(&scene->promptButtons[2], 0);
  SetSpriteAnimParams(&scene->promptButtons[3], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[3])->setup(gPromptButton3Layout, RECEIVER(scene));
  PRIORITY(scene->promptButtons[3]) = 3;
  SetControlVisibility(&scene->promptButtons[3], 0);
  SetSpriteAnimParams(&scene->promptButtons[4], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[4])->setup(gPromptButton4Layout, RECEIVER(scene));
  SetControlVisibility(&scene->promptButtons[4], 0);
  SetSpriteAnimParams(&scene->promptButtons[5], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[5])->setup(gPromptButton5Layout, RECEIVER(scene));
  PRIORITY(scene->promptButtons[5]) = 3;
  SetControlVisibility(&scene->promptButtons[5], 0);
  SetSpriteAnimParams(&scene->promptButtons[6], SPRITE_FILES(scene), 0);
  ((SpriteControl *)&scene->promptButtons[6])->setup(target_020c16fc, RECEIVER(scene));
  PRIORITY(scene->promptButtons[6]) = 3;
  SetControlVisibility(&scene->promptButtons[6], 0);
  PlaceDisplayObject(&scene->widgets[0], 0, 0);
  MoveUpThen(&scene->widgets[0], 32, 8, RECEIVER(scene), gSceneNoCallback);
  scene->widgets[0].step = gSceneSteps[SCENE_STEP_BG_SCROLL_C4];
  JumpMotionToEnd(scene->widgets[0].motion);
  scene->widgets[0].flags |= SCENE_CONTROL_LOCKED;
  AddDisplayChild(&scene->promptList, &scene->promptButtons[0]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[1]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[2]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[3]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[4]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[5]);
  AddDisplayChild(&scene->promptList, &scene->promptButtons[6]);
  scene->promptList.receiver = RECEIVER(scene);
  SetControlVisibility(&scene->promptList, 0);
  scene->promptList.flag21 = 1;
}
