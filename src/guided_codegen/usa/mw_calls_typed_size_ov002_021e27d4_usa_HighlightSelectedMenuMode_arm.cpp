/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenUnlockAnnouncement ov002_021e27d4_usa_HighlightSelectedMenuMode
#define gScreens target_020c94f4
#define SetControlVisibility target_0200ea20
#define ComputeMenuWindowCoordinates target_02046830
#define MoveControlToControl target_0200ef78
#define StartMaskTransition target_020463c0
#define UnlockFinalMenuEntries target_021e26b0
#define gNoCallback target_020bfc00
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
/* This source does not include wwdiy/shop.h: with scene.h's ScreenSettings
 * type for gScreens the store to word 0x114 compiles with other registers,
 * and an int array of the same symbol cannot be declared next to it. The
 * offsets are those of ShopScene (wwdiy/shop.h): */
#define SHOP_CONTROL_FLAGS 0x58        /* base.control.flags */
#define SHOP_ANNOUNCED_STAGE 0x2dc4c   /* announcedStage */
#define SHOP_TEXT_WIDGET 0x21c9c       /* textWidget */
#define SHOP_TEXT_WIDTH 0x21cb6        /* textWidget.halfWidth */
#define SHOP_TEXT_HEIGHT 0x21cb8       /* textWidget.halfHeight */
#define SHOP_TEXT_DONE 0x21d50         /* textWidget.done */
#define SHOP_TEXT_FLAGS_C8 0x21d64     /* textWidget.bits */
#define SHOP_TEXT_UNKNOWN_CA 0x21d66   /* textWidget.shape */
#define SHOP_TEXT_UNKNOWN_CC 0x21d68   /* textWidget.radius */
#define SHOP_STAGE_TILE_5 0xb774       /* stageTiles[5] */
#define SHOP_STAGE_TILE_6 0xb8e4       /* stageTiles[6] */
#define SHOP_STEP_APPLY_WIDGET_MODE 2  /* gShopSteps entries */
#define SHOP_STEP_HIGHLIGHT_MODE 128
extern "C" {
extern MemberCallbackRecord gNoCallback, target_021ef7c0[]; /* gShopSteps */
extern int gScreens[];
void SetControlVisibility(u8 *, int), ComputeMenuWindowCoordinates(u8 *, int, int),
    MoveControlToControl(u8 *, u8 *), StartMaskTransition(u8 *, int, int, int),
    UnlockFinalMenuEntries(u8 *, u8 *);
}

/* Done callback that starts the unlock announcement of the scene's
 * announcedStage: for stages 5 and 6 the text widget opens over the
 * stage's tile (20 x 20) and runs ApplySelectedWidgetMode
 * (SHOP_STEP_HIGHLIGHT_MODE or SHOP_STEP_APPLY_WIDGET_MODE) when open,
 * setting bit 0 of gScreens word 0x114 (main screen); for 18,
 * UnlockFinalMenuEntries. Locks the scene's control. */
extern "C" void OpenUnlockAnnouncement(u8 *scene,
                                                             u8 *widget) {
  *(MemberCallbackRecord *)(widget + 180) = gNoCallback; /* done */
  scene[SHOP_CONTROL_FLAGS] |= 128; /* SCENE_CONTROL_LOCKED */
  switch (*(int *)(scene + SHOP_ANNOUNCED_STAGE)) {
  case 5: {
    SetControlVisibility(scene + SHOP_TEXT_WIDGET, 1);
    ComputeMenuWindowCoordinates(scene + SHOP_TEXT_WIDGET, 16, 1);
    MoveControlToControl(scene + SHOP_TEXT_WIDGET, scene + SHOP_STAGE_TILE_5);
    scene[SHOP_TEXT_UNKNOWN_CA] = 1;
    *(short *)(scene + SHOP_TEXT_WIDTH) = 20;
    *(short *)(scene + SHOP_TEXT_HEIGHT) = 20;
    *(short *)(scene + SHOP_TEXT_UNKNOWN_CC) = 20;
    scene[SHOP_TEXT_FLAGS_C8] |= 4;
    StartMaskTransition(scene + SHOP_TEXT_WIDGET, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[SHOP_STEP_HIGHLIGHT_MODE];
    p.encodedThisAdjustment -= 112; /* SCENE_CALLBACK_ADJUST */
    *(MemberCallbackRecord *)(scene + SHOP_TEXT_DONE) = p;
    gScreens[0x114 / 4] |= 1;
    break;
  }
  case 6: {
    SetControlVisibility(scene + SHOP_TEXT_WIDGET, 1);
    ComputeMenuWindowCoordinates(scene + SHOP_TEXT_WIDGET, 16, 1);
    MoveControlToControl(scene + SHOP_TEXT_WIDGET, scene + SHOP_STAGE_TILE_6);
    scene[SHOP_TEXT_UNKNOWN_CA] = 1;
    *(short *)(scene + SHOP_TEXT_WIDTH) = 20;
    *(short *)(scene + SHOP_TEXT_HEIGHT) = 20;
    *(short *)(scene + SHOP_TEXT_UNKNOWN_CC) = 20;
    scene[SHOP_TEXT_FLAGS_C8] |= 4;
    StartMaskTransition(scene + SHOP_TEXT_WIDGET, 1, 16, -1);
    MemberCallbackRecord p = target_021ef7c0[SHOP_STEP_APPLY_WIDGET_MODE];
    p.encodedThisAdjustment -= 112; /* SCENE_CALLBACK_ADJUST */
    *(MemberCallbackRecord *)(scene + SHOP_TEXT_DONE) = p;
    gScreens[0x114 / 4] |= 1;
    break;
  }
  case 18:
    UnlockFinalMenuEntries(scene, widget);
    break;
  }
}
