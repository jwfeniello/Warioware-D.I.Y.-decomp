/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangePage ov005_021fbe44_usa_ChangeTransferPanel
#define gNoCallback target_020bfc00
#define SetSpriteAnimationIndex target_0200aa2c
#define IsInWarehouse target_021fa288
#define SetSignalShown target_02201bec
#define SetCenterStep target_021fc004
#define HideWirelessMarks target_02201c78
#define HideSelectionMarks target_02202574
#define SetControlVisibility target_0200ea20
#define IsInStore target_021ea9f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef void (CenterScene::*Page)(int show, unsigned char first, int prepare);
extern "C" {
extern Page gNoCallback;
void SetSignalShown(CenterScene *, int, int), SetCenterStep(CenterScene *, int, Page),
    HideWirelessMarks(CenterScene *), HideSelectionMarks(CenterScene *),
    SetSpriteAnimationIndex(unsigned char *, short), SetControlVisibility(unsigned char *, int);
int IsInWarehouse(CenterScene *), IsInStore(CenterScene *);
}
/* Animations of the top screen's sign and worker. */
#define ANIM_SIGN_NONE 0               /* and the sign is hidden */
#define ANIM_SIGN_WAREHOUSE 44
#define ANIM_SIGN_STORE 45
#define ANIM_WORKER 47
#define ANIM_WORKER_WAREHOUSE 48
/* Offsets: the scene comes in as bytes, the fields compile differently. */
#define PAGE *(Page *)(bytes + 0x253c)  /* CenterScene.page */
#define NEXT_PAGE *(Page *)(bytes + 0x2544)
#define QUIET_BUTTONS bytes[0x254f]
#define TOP_SPRITES 0x27dc             /* CenterScene.topSprites */
#define IMAGE_OFFSET 200               /* MenuSprite.image */

#define scene ((CenterScene *)bytes)

/* Changes from the page shown to nextPage: calls the old one to put its
 * controls away (show 0), clears the step, the signal, the marks and the
 * buttons' locks, and calls the new one to place its own (show 1). Buttons
 * switch without their animation meanwhile. Also sets the sign over the
 * Center's own ("Warehouse", "NinSoft Store" or none: topSprites[4]) and the
 * person on the top screen. */
extern "C" void ChangePage(unsigned char *bytes) {
  QUIET_BUTTONS = 1;
  scene->focused = 0;
  if (PAGE)
    (scene->*PAGE)(0, scene->nextPageFirst, 0);
  SetSignalShown(scene, 0, 0);
  SetCenterStep(scene, 0, gNoCallback);
  scene->timer = 0;
  HideWirelessMarks(scene);
  for (int i = 0; i < CENTER_BUTTONS; ++i)
    ((MenuSprite *)(bytes + 0x4adc))[i].flags &= ~SCENE_CONTROL_LOCKED; /* footerButtons */
  HideSelectionMarks(scene);
  if (NEXT_PAGE)
    (scene->*NEXT_PAGE)(1, scene->nextPageFirst, 0);
  PAGE = NEXT_PAGE;
  NEXT_PAGE = gNoCallback;
  QUIET_BUTTONS = 0;
  MenuSprite *sprites = (MenuSprite *)(bytes + TOP_SPRITES);
  short sign = ANIM_SIGN_NONE;
  unsigned char *signSprite = (unsigned char *)(sprites + CENTER_TOP_SPRITE4);
  if (IsInWarehouse(scene))
    sign = ANIM_SIGN_WAREHOUSE;
  else if (IsInStore(scene))
    sign = ANIM_SIGN_STORE;
  SetSpriteAnimationIndex(signSprite + IMAGE_OFFSET, sign);
  SetControlVisibility(signSprite, sign != ANIM_SIGN_NONE);
  unsigned char *spritesAgain = bytes + TOP_SPRITES;
  short worker = ANIM_WORKER;
  if (IsInWarehouse(scene))
    worker = ANIM_WORKER_WAREHOUSE;
  SetSpriteAnimationIndex(spritesAgain + (CENTER_TOP_WORKER * sizeof(MenuSprite) + IMAGE_OFFSET), worker);
}
