/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterMainMenuBuilding ov001_021dfbe4_usa_m2c_consensus_composed
#define RequestSceneMode target_02002298
#define gNoCallback target_020bfc00
#define gShopEntryBooth target_021a2b94
#define gShopEntryMessage target_021a2b98
#define gShopEntryMode target_021a2c60
#define gShopFreshEntry target_020c0b55
#define gShopEntryHome target_021a2b67
#define ReturnToPreviousScene target_020022b0
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

extern SceneCallback gNoCallback;
extern s32 gMainMenuSelection;
/* Globals of the Shop (ov002) cleared when it is opened; their meaning is
 * not known here. */
extern s32 gShopEntryBooth;
extern s32 gShopEntryMessage;
extern s32 gShopEntryMode;
extern s8 gShopFreshEntry;
extern s8 target_020c0b56;
extern s8 gShopEntryHome;
extern s8 target_021a2b68;
void RequestSceneMode();
void ReturnToPreviousScene();

/* Opens the selected building once the zoom and fade-out have ended
 * (MAIN_MENU_CALLBACK_ENTER_OPTION): stops the zoom and requests the
 * building's scene mode; opening the Shop also resets some of its
 * globals. */
void EnterMainMenuBuilding(MainMenu *menu) {
    menu->fade.step = gNoCallback;
    switch (gMainMenuSelection) {
    case MAIN_MENU_HOUSE:
        RequestSceneMode(menu->base.manager, SCENE_MODE_STUDIO);
        return;
    case MAIN_MENU_SHOP:
        RequestSceneMode(menu->base.manager, SCENE_MODE_SHOP);
        gShopEntryMode = 0;
        gShopEntryBooth = 0;
        gShopEntryMessage = 0;
        gShopFreshEntry = 1;
        gShopEntryHome = 0;
        target_020c0b56 = 1;
        target_021a2b68 = 0;
        return;
    case MAIN_MENU_CENTER:
        RequestSceneMode(menu->base.manager, SCENE_MODE_CENTER);
        return;
    case MAIN_MENU_COMPANY:
        RequestSceneMode(menu->base.manager, SCENE_MODE_COMPANY);
        return;
    case MAIN_MENU_FACTORY:
        RequestSceneMode(menu->base.manager, SCENE_MODE_FACTORY);
        return;
    default:
        ReturnToPreviousScene(menu->base.manager);
        return;
    }
}
