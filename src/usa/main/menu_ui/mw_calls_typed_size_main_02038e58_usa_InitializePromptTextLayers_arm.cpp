/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitializePromptTextLayers main_02038e58_usa_InitializePromptTextLayers
#define gSceneSteps target_020c1478
#define gFont target_021a0a38
#define InitCanvasSurface target_01ff82f0
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define FillTilemapSequence target_02009770
#define NNS_G2dCharCanvasInitForBG target_0208b098
#define NNS_G2dTextCanvasInit target_0203734c
#define AddDisplayChild target_02010eb0
#define gBgLayers target_021a0ad0
#define gSubBg1 target_021a0b34
#define str_Menu_Misc_020c1a88 target_020c1a88
#define str_MBaseBBoard_NCGR target_020c1ae4
#define SetRomDirectory target_0200136c
#define LoadCharacterGraphicsFile target_020088e0
#define QueueCanvasToVram target_01ff87cc
#define MoveDisplayObjectTo target_0200f084
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/menu_ui.h"
typedef unsigned char u8;
/* The scene as a class with its control as second base: static_cast to
 * the base gives the receiver the widgets' callbacks run on. Writing
 * &scene->control instead drops the null check the cast compiles to. */
struct SceneFirstBase {
  u8 bytes[0x38];
};
struct SceneReceiver {
  u8 active;
};
struct SceneClass : SceneFirstBase, SceneReceiver {};
#define SCENE_RECEIVER(scene) ((void *)static_cast<SceneReceiver *>((SceneClass *)(scene)))
/* Bit 0 of a widget's byte 0x2C (its motion's flags), probably makes the
 * motion run. */
struct MotionFlags {
  u8 active : 1;
};
extern "C" {
extern u8 str_Menu_Misc_020c1a88[], str_MBaseBBoard_NCGR[], gFont[];
void SetRomDirectory(u8 *), InitCanvasSurface(CanvasSurface *, int, int),
    LoadCharacterGraphicsFile(int, u8 *, int, int), FillTilemapRange(BgLayer *, int),
    CopyTilemapRectangle(BgLayer *, int, int, int, int, u8 *, int, int),
    FillTilemapSequence(BgLayer *, int, int, int, int, int),
    NNS_G2dCharCanvasInitForBG(SceneCharCanvas *, u8 *, int, int, int),
    NNS_G2dTextCanvasInit(SceneTextCanvas *, SceneCharCanvas *, u8 *, int, int),
    QueueCanvasToVram(CanvasSurface *, int, int),
    MoveDisplayObjectTo(SceneWidget *, int, int, int, int),
    AddDisplayChild(SceneList *, SceneWidget *);
}

#define BAR_SCREEN_SUB_BG1 5             /* gBgLayers index of sub BG1 */
#define BAR_SCREEN_SUB_BG2 6             /* and of sub BG2 */
#define BAR_FIRST_TILE 0x10              /* barImages[0]'s first character in sub BG2 */
#define BAR_TEXT_FIRST_TILE 0x70         /* barImages[1]'s in sub BG1 */
/* VRAM target of barImages[0]: sub engine, BG, BG2 (canvas.h). */
#define BAR_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2)
#define BAR_VRAM 0x200

/* Sets up the message bar at the bottom of the sub screen: loads its
 * characters (Menu/Misc, MBaseBBoard.NCGR), makes the two 27 x 3-tile
 * images, fills sub BG2 and BG1 rows 20-23 with the bar frames from
 * barTilemap (the alternate frame on BG2 if `alternate`) and the images'
 * characters, scrolls both BGs to x -2, and prepares widgets[2] (at x 2,
 * y 32; step SCENE_STEP_BG_SCROLL_1E4, DrawMessageBarText as callbackA4,
 * UpdateMessageBar when its motion ends) and the bar's text canvases.
 * `message` becomes barDefaultMessage. With `attach`, widgets[1] (step
 * SCENE_STEP_BG_SCROLL_1EC) is moved to (2, 32) and attached to the
 * control too; widgets[2] always is. */
extern "C" void InitializePromptTextLayers(SceneBase *scene, const char *message,
                                           u8 alternate, int attach) {
  SetRomDirectory(str_Menu_Misc_020c1a88);
  scene->barAlternate = alternate;
  InitCanvasSurface(&scene->barImages[0], BAR_COLUMNS, BAR_ROWS);
  InitCanvasSurface(&scene->barImages[1], BAR_COLUMNS, BAR_ROWS);
  LoadCharacterGraphicsFile(BAR_TARGET, str_MBaseBBoard_NCGR, 0, 0);
  gBgLayers[BAR_SCREEN_SUB_BG2].visible = 1;
  FillTilemapRange(&gSubBg2, 0);
  CopyTilemapRectangle(&gSubBg2, 0, BAR_TOP_ROW, 32, 4, scene->barTilemap, 0,
                       ((scene->barAlternate != 0) << 2));
  FillTilemapSequence(&gSubBg2, 4, BAR_TOP_ROW + 1, (BAR_PALETTE << 12) | BAR_FIRST_TILE,
                      BAR_COLUMNS, BAR_ROWS);
  gBgLayers[BAR_SCREEN_SUB_BG1].visible = 1;
  FillTilemapRange(&gSubBg1, 0);
  CopyTilemapRectangle(&gSubBg1, 0, BAR_TOP_ROW, 32, 4, scene->barTilemap, 0, 8);
  FillTilemapSequence(&gSubBg1, 4, BAR_TOP_ROW + 1,
                      (BAR_PALETTE << 12) | BAR_TEXT_FIRST_TILE, BAR_COLUMNS, BAR_ROWS);
  gScreens[SCREEN_SUB].bgScroll[1][0] = -2;
  gScreens[SCREEN_SUB].bgScroll[2][0] = -2;
  /* Each store names the widget again: a local pointer to it compiles to
   * a different register allocation. */
  MENU_BAR_WIDGET_OF(scene)->x = 2;
  MENU_BAR_WIDGET_OF(scene)->y = MENU_BAR_REST_Y;
  MENU_BAR_WIDGET_OF(scene)->receiver = SCENE_RECEIVER(scene);
  MENU_BAR_WIDGET_OF(scene)->step = gSceneSteps[SCENE_STEP_BG_SCROLL_1E4];
  SceneCallback draw = gSceneSteps[SCENE_STEP_DRAW_BAR_TEXT];
  draw.adjust -= SCENE_CALLBACK_ADJUST;
  scene->widgets[MENU_BAR_WIDGET].callbackA4 = draw;
  SceneCallback update = gSceneSteps[SCENE_STEP_UPDATE_BAR];
  update.adjust -= SCENE_CALLBACK_ADJUST;
  MENU_BAR_WIDGET_OF(scene)->done = update;
  NNS_G2dCharCanvasInitForBG(&scene->barCanvas, scene->barImages[0].pixels, BAR_COLUMNS,
                             BAR_ROWS, MENU_CHAR_COLORMODE_16);
  NNS_G2dTextCanvasInit(&scene->barTextCanvas, &scene->barCanvas, gFont, 0, 4);
  SceneCharCanvas characters;
  SceneTextCanvas text;
  NNS_G2dCharCanvasInitForBG(&characters, scene->barImages[0].pixels, BAR_COLUMNS, BAR_ROWS,
                             MENU_CHAR_COLORMODE_16);
  NNS_G2dTextCanvasInit(&text, &characters, gFont, 0, 0);
  ((const MenuCharCanvasMethods *)characters.methods)->clear(&characters, 1);
  scene->barDefaultMessage = message;
  QueueCanvasToVram(&scene->barImages[0], BAR_TARGET, BAR_VRAM);
  if (attach) {
    ((MenuWidget *)&scene->widgets[1])->x = 2;
    ((MenuWidget *)&scene->widgets[1])->receiver = SCENE_RECEIVER(scene);
    ((MenuWidget *)&scene->widgets[1])->step = gSceneSteps[SCENE_STEP_BG_SCROLL_1EC];
    MoveDisplayObjectTo(&scene->widgets[1], 2, 32, 16, 1);
    ((MotionFlags *)&scene->widgets[1].motion[8])->active = 1;
    AddDisplayChild(&scene->control, &scene->widgets[1]);
  }
  AddDisplayChild(&scene->control, &scene->widgets[MENU_BAR_WIDGET]);
}
