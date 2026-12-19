/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenStageThemeDialog ov002_021e3cb4_usa_ShowSelectedRecordDialog_v0
#define gNoCallback target_020bfc00
#define GetThemeStageIndex target_021ec6dc
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ShowButtonStateAndPlaySound target_02037bd4
#define SetPromptLayout target_02038880
#define ShowPromptPair target_0203812c
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* The scene as C++ sees it for its callbacks: the control (a second base
 * at 0x38) is what they run on, so converting a scene callback to a
 * control callback lowers the adjustment by SCENE_CALLBACK_ADJUST. */
struct ShopSceneHead { u8 base[0x38]; };
struct ShopSceneControl { int vtable; };
struct ShopSceneClass : ShopSceneHead, ShopSceneControl {};
typedef void (ShopSceneClass::*ShopStepFn)();
typedef void (ShopSceneControl::*ControlCallback)();

extern "C" {
extern ShopStepFn gShopSteps[];
extern ControlCallback gNoCallback;
extern int gShopSlot;
extern u8 gMessageBank[], gSaveStageThemes[];
int GetThemeStageIndex(ShopScene *, int), GetMessageString(u8 *, int);
void ShowButtonStateAndPlaySound(ShopScene *, int, int, int, int),
    SetPromptLayout(ShopScene *, int, int, int, int, int, int, int, int, BgLayer *, int,
                             int, int, int, int, int, int),
    ShowPromptPair(ShopScene *, SceneList *, ControlCallback, ControlCallback,
                                   ControlCallback, ControlCallback),
    PlaceDisplayObjectAt(MenuSprite *, MenuSprite *);
}

/* Press callback of the stage plate's "Change Design" button (steps 80 and
 * 136): when stages 18-21 exist (SHOP_FLAG2_LAST_STAGES) and gShopSlot is
 * one of the Shuffle stages 9-13 (GetThemeStageIndex is not -1), presses
 * the button and opens the "Change Design" window with the dialog list;
 * its first button runs ApplySelectedMenuBadge (SHOP_STEP_APPLY_THEME). The
 * marker dialogSprites[5] is put on the stage's current theme, whose
 * number it keeps in its id. */
extern "C" void OpenStageThemeDialog(ShopScene *scene, int button) {
  if (gShopSlot >= 0 && gShopSlot < SHOP_STAGES &&
      ((ShopFlag2Bits *)&scene->flags2)->lastStages) {
    int isThemeStage = GetThemeStageIndex(scene, gShopSlot) != -1;
    if (isThemeStage) {
      ShowButtonStateAndPlaySound(scene, button, 0, 1, 0);
      SetPromptLayout(scene, 6, 4, 20, 13, 9, 7, 14, 6, &scene->windowTilemap,
                               GetMessageString(gMessageBank, SHOP_MSG_CHANGE_DESIGN), 0x300, 0,
                               1, 2, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND);
      ShowPromptPair(scene, &scene->dialogList,
                                     static_cast<ControlCallback>(gShopSteps[SHOP_STEP_APPLY_THEME]),
                                     gNoCallback, gNoCallback, gNoCallback);
      u8 theme = gSaveStageThemes[GetThemeStageIndex(scene, gShopSlot)];
      scene->dialogSprites[5].id = theme;
      PlaceDisplayObjectAt(&scene->dialogSprites[5], &scene->dialogSprites[theme]);
    }
  }
}
