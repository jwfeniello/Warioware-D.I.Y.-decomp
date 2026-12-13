/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayOutFinalStageTiles ov002_021e6104_usa_AnimateMenuTileExit
#define gShopStageTileLayout target_021f1d4c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define StartMenuTileExitAnimation target_021e6364
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern "C" {
/* data_ov002_021f1d4c: a layout table (MenuLayout records) of the stage
 * view, indexed by stage tile; x and y are where each tile moves here. */
extern MenuLayout gShopStageTileLayout[];
extern MemberCallbackRecord gShopSteps[];
extern int gShopSlot;
void UpdateAnimationTimer(u8 *), StartWidgetMotionDefault(u8 *, int, int, int, int, int),
    StartWidgetMotion(u8 *, int, int, int, int, int, int),
    MoveWidgetToAbsolutePositionAlt(MenuSprite *, int, int, int, int),
    StartMenuTileExitAnimation(ShopScene *, MenuSprite *), SetControlVisibility(MenuSprite *, int);
}

/* Lays the stage tiles out again when stages 18-21 appear (called by
 * 0x021e26b0, the unlock of the final stages): locks the scene control,
 * clears the page widget's arrow id (byte 0xBC) and gives it a 60-frame
 * motion whose callbackA4 is LoadSceneBackgroundTilemap
 * (SHOP_STEP_MONITOR_TILEMAPS) and whose done callback is
 * OpenSelectedEntryPrompt (SHOP_STEP_THEME_PROMPT). Over 16 frames tiles
 * 0-17 with their marks, tiles 23 and 24 and the highlight
 * (stageTiles[22], on gShopSlot's place) move to their places in the
 * layout table; tiles 18-21, their marks and tile 25 start their
 * StartMenuTileExitAnimation. The highlight is hidden. */
extern "C" void LayOutFinalStageTiles(ShopScene *scene) {
  scene->base.control.flags |= SCENE_CONTROL_LOCKED;
  ((u8 *)&scene->pageWidget)[0xBC] = 0;
  UpdateAnimationTimer(scene->pageWidget.motion);
  StartWidgetMotionDefault(scene->pageWidget.motion, 0, -1, 0, 0, 0);
  StartWidgetMotion(scene->pageWidget.motion, 8, -1, 0, 0, 0, 8);
  StartWidgetMotion(scene->pageWidget.motion, 16, -1, 0, 0, 0, 8);
  StartWidgetMotionDefault(scene->pageWidget.motion, 60, -1, 0, 0, 0);
  {
    MemberCallbackRecord cb = gShopSteps[SHOP_STEP_MONITOR_TILEMAPS];
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&((SceneWidget *)&scene->pageWidget)->callbackA4 = cb;
  }
  {
    MemberCallbackRecord cb = gShopSteps[SHOP_STEP_THEME_PROMPT];
    cb.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->pageWidget.done = cb;
  }
  int selected = gShopSlot;
  MoveWidgetToAbsolutePositionAlt(&scene->stageTiles[22], gShopStageTileLayout[selected].x,
                                  gShopStageTileLayout[selected].y, 16, 1);
  for (int i = 0; i < 18; i++) {
    short x = gShopStageTileLayout[i].x, y = gShopStageTileLayout[i].y;
    MoveWidgetToAbsolutePositionAlt(&scene->stageTiles[i], x, y, 16, 1);
    MoveWidgetToAbsolutePositionAlt(&scene->stageMarks[i], x, y, 16, 1);
  }
  for (int i = 23; i < 25; i++)
    MoveWidgetToAbsolutePositionAlt(&scene->stageTiles[i], gShopStageTileLayout[i].x,
                                    gShopStageTileLayout[i].y, 16, 1);
  for (int i = 18; i <= 21; i++) {
    StartMenuTileExitAnimation(scene, &scene->stageTiles[i]);
    StartMenuTileExitAnimation(scene, &scene->stageMarks[i]);
  }
  StartMenuTileExitAnimation(scene, &scene->stageTiles[25]);
  SetControlVisibility(&scene->stageTiles[22], 0);
}
