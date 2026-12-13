/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishBoothSlide ov002_021e5704_usa_native_null
#define StartBoothSlide target_021e5650
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define LoadTileResourceAt target_02008fac
#define InitializeMenuSlotDisplay target_021e5b10
#define SelectBoothOption target_021e7d4c
#define SelectRankingBoothOption target_021e7f88
#define FinishListAnimations target_021ea6d4
#define SetMenuEntryAnimationState target_021eb1ec
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

/* A callback of the scene's control, as a C++ pointer to member; storing
 * the null pointer clears both words. */
class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
/* gBgLayers[3], main BG3 (gMainBg2 is [2]). */
extern "C" BgLayer target_021a0b0c;
extern "C" s32 QueueCanvasToVramDmaCopy(...);
extern "C" s32 LoadTileResourceAt(...);
extern "C" s32 gShopBooth;
extern "C" s32 StartBoothSlide(...);
extern "C" s32 InitializeMenuSlotDisplay(...);
extern "C" s32 SelectBoothOption(...);
extern "C" s32 SelectRankingBoothOption(...);
extern "C" s32 FinishListAnimations(...);
extern "C" s32 SetMenuEntryAnimationState(...);

/* Done callback of the slide to another booth (step 130, after
 * SlideToAdjacentMenuPage): runs StartBoothSlide once more,
 * clears the main screen's BG2 positions (words 0x8C-0x90 and 0xAC-0xB0),
 * copies main BG3's tilemap into BG2 and uploads the new booth's picture to
 * main BG2 (VRAM target 0x16 = GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2),
 * clears the widget's callbacks, selects option 0 of the booth (booth 3:
 * its single option), refreshes the action list and the slot display, and
 * unlocks the scene control. The variadic declarations are kept from the
 * matched source. */
extern "C" void FinishBoothSlide(ShopScene *scene, SceneWidget *widget) {
    StartBoothSlide(scene, (s32) widget);
    SHOP_SCREEN_WORD(0xAC) = 0;
    SHOP_SCREEN_WORD(0xB0) = 0;
    SHOP_SCREEN_WORD(0x8C) = 0;
    SHOP_SCREEN_WORD(0x90) = 0;
    LoadTileResourceAt(&gMainBg2, 0, &target_021a0b0c);
    QueueCanvasToVramDmaCopy(&scene->boothImages[gShopBooth], 0x16, 0, 0, 0x4000);
    *(Callback *)&widget->step = 0;
    *(Callback *)&widget->callbackA4 = 0;
    *(Callback *)&widget->done = 0;
    if (gShopBooth != 3) {
        SelectBoothOption(scene, 0, 1);
    } else {
        SelectRankingBoothOption(scene, 0, 1);
    }
    FinishListAnimations(scene, (s32) &scene->actionList);
    SetMenuEntryAnimationState((s32) scene, 1, 0);
    InitializeMenuSlotDisplay(scene);
    scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
}
