/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SlideToAdjacentBooth ov002_021e1e38_usa_SlideToAdjacentMenuPage
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define SetMenuEntryAnimationState target_021eb1ec
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define UpdateAnimationTimer target_0200d814
#define SetWidgetListVisibility target_020116a4
#define ActivateButtonAndPlaySound target_02037bd4
#define ChangeView target_021e647c
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/shop.h"
/* The scene as C++ classes, for the callback table's member pointers: the
 * base up to the control and the control as the second base. A step
 * stored on a control is the table entry cast to the control's class
 * (static_cast lowers the adjustment by SCENE_CALLBACK_ADJUST). */
struct Receiver {
  u8 base[56];
};
struct Parent {
  int entry;
};
struct Scene : Receiver, Parent {};
typedef void (Scene::*Action)();
typedef void (Parent::*Binding)();
extern "C" {
extern int gShopBooth, gShopKind, gShopView;
extern Action gShopSteps[];
void SetControlVisibility(void *, int),
    SetMenuEntryAnimationState(ShopScene *, int, int), QueueCanvasToVramDmaCopy(CanvasSurface *, int, int, int, int),
    LoadTileResourceAt(u8 *, int, BgLayer *), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, int, int, short, short, int),
    SetWidgetListVisibility(void *, int), ActivateButtonAndPlaySound(ShopScene *, MenuSprite *, int, int, int),
    ChangeView(ShopScene *, int, int);
}

/* Press callback of the four booth arrows (categorySprites[7]-[10],
 * enum ShopArrow): moves gShopBooth one booth that way on the 2 x 2 grid
 * and, when that booth exists, switches to it: view 3 for booth 3, else
 * view 2 with gShopKind = the booth. Loads the new booth's sub screen
 * picture and tilemap, sets main screen words 0xAC/0xB0 to the opposite
 * of the move (probably a scroll offset) and slides the page widget by a
 * screen (256 x 192) with an eighth-step bounce
 * (step SHOP_STEP_WIDGET_BOUNDS, then SHOP_STEP_CATEGORY_SLOTS), hides
 * the option and category lists, and locks the scene's control. */
extern "C" void SlideToAdjacentBooth(ShopScene *s, MenuSprite *button) {
  u8 *display = (u8 *)gScreens;
  short dx = 0, dy = 0;
  int page = gShopBooth;
  switch (button->id - SHOP_ARROW_UP) {
  case SHOP_ARROW_UP - SHOP_ARROW_UP:
    dy = -192;
    page -= SHOP_BOOTH_COLUMNS;
    break;
  case SHOP_ARROW_DOWN - SHOP_ARROW_UP:
    dy = 192;
    page += SHOP_BOOTH_COLUMNS;
    break;
  case SHOP_ARROW_LEFT - SHOP_ARROW_UP:
    dx = -256;
    --page;
    break;
  case SHOP_ARROW_RIGHT - SHOP_ARROW_UP:
    dx = 256;
    ++page;
    break;
  }
  if (page < 0 || page >= SHOP_BOOTHS)
    return;
  SetMenuEntryAnimationState(s, 0, 0);
  gShopBooth = page;
  gShopView = page == 3 ? SHOP_VIEW_FOURTH_BOOTH : SHOP_VIEW_BOOTH;
  if (page < 3)
    gShopKind = page;
  else
    gShopKind = 0;
  /* Main screen words 0x8C-0xB0 (not named in ScreenSettings). */
  *(int *)(display + 0x8c) = 0;
  *(int *)(display + 0x90) = 0;
  *(int *)(display + 0xac) = -dx;
  *(int *)(display + 0xb0) = -dy;
  QueueCanvasToVramDmaCopy(&s->boothImages[gShopBooth], 23, 0, 0, 0x4000);
  LoadTileResourceAt((u8 *)&gMainBg3, 0, &s->boothTilemaps[gShopBooth]);
  s->pageWidget.x = 0;
  s->pageWidget.y = 0;
  UpdateAnimationTimer(s->pageWidget.motion);
  StartWidgetMotionDefault(s->pageWidget.motion, 0, -1, dx, dy, 1);
  StartWidgetMotionDefault(s->pageWidget.motion, 9, -1, -dx / 8, -dy / 8, 0);
  ((u8 *)&s->pageWidget)[0xbc] = button->id; /* the arrow, at pageWidget + 0xBC */
  *(Binding *)&s->pageWidget.step = static_cast<Binding>(gShopSteps[SHOP_STEP_WIDGET_BOUNDS]);
  *(Binding *)&s->pageWidget.done = static_cast<Binding>(gShopSteps[SHOP_STEP_CATEGORY_SLOTS]);
  SetControlVisibility(&s->optionList, 0);
  SetWidgetListVisibility(&s->categoryList, 0);
  SetControlVisibility(&s->categorySprites[15], 1);
  SetControlVisibility(button, 1);
  ActivateButtonAndPlaySound(s, button, 0, 1, 0);
  s->base.control.flags |= SCENE_CONTROL_LOCKED;
  ChangeView(s, gShopView, 0);
}
