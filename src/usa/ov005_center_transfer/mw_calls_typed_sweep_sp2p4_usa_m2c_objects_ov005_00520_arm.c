/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterBioPage ov005_021f6970_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToStoreShelfFromBio ov005_021f6c98_usa_m2c_objects_sweep_sp2p4_args
#define ReturnToStoreShelfFromPlacement ov005_021f6d9c_usa_m2c_objects_sweep_sp2p4_args
#define PressFriendChange ov005_021f8098_usa_m2c_objects_sweep_sp2p4_args
#define PressFriendRegisterCode ov005_021f8138_usa_m2c_objects_sweep_sp2p4_args
#define PressFriendRegisterWireless ov005_021f81e4_usa_m2c_objects_sweep_sp2p4_args
#define SetFooterButton target_0220185c
#define SetBoardScreen target_021fa784
#define SetPage target_021fbcd8
#define SlideToPage target_021fbd50
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define LoadStoreGraphics target_021ef884
#define UpdateOwnedStoreGames target_021f00d8
#define LoadCatalog target_02202a90
/* NAMES END */
#include "wwdiy/center.h"
#include "wwdiy/center_exchange.h"
void LoadStoreGraphics();
void UpdateOwnedStoreGames();
void SetBoardScreen();
void SetPage();
void SlideToPage();
void SetFooterButton();
void StartCenterFadeIn();
void LoadCatalog();
extern SceneCallback gNoCallback;
extern SceneCallback gCenterStepShowFriendEntryPage;
extern SceneCallback gCenterStepShowBioPage;
extern SceneCallback gCenterStepShowWirelessRegistration;
extern SceneCallback gCenterStepShowFriendEntryPage_2;
extern SceneCallback gCenterStepShowStoreShelf;
extern SceneCallback gCenterStepShowStoreShelf_2;

/* Behind the dark screen: from the store's shelf to the Big Name Bio. */
void EnterBioPage(CenterScene *scene) {
    SetPage(scene, gCenterStepShowBioPage, 1);
    StartCenterFadeIn(scene, gNoCallback);
}

/* Behind the dark screen: from the bio back to the store's shelf. */
void ReturnToStoreShelfFromBio(CenterScene *scene) {
    SetPage(scene, gCenterStepShowStoreShelf_2, 0);
    StartCenterFadeIn(scene, gNoCallback);
}

/* The game from the store is on the player's shelf: looks up again what the
 * player has and goes back to the store's shelf with its graphics. */
void ReturnToStoreShelfFromPlacement(CenterScene *scene) {
    LoadCatalog(scene, SAVE_KIND_GAME, 1);
    UpdateOwnedStoreGames(scene);
    SetPage(scene, gCenterStepShowStoreShelf, 0);
    LoadStoreGraphics(scene, 1, 0);
}

/* The friend roster's buttons. Each leaves only the pressed button on and
 * opens its page. "Change": the friend's name and code to edit. */
void PressFriendChange(CenterScene *scene) {
    SetBoardScreen(scene, CENTER_LAYOUT_FRIENDS);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 1, 0);
    SlideToPage(scene, 0, gCenterStepShowFriendEntryPage, 1);
}

/* "Register with friend code": the name and code of a new friend. */
void PressFriendRegisterCode(CenterScene *scene) {
    SetBoardScreen(scene, CENTER_LAYOUT_FRIENDS);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 1, 0);
    SlideToPage(scene, 0, gCenterStepShowFriendEntryPage_2, 1);
}

/* "Register wirelessly": exchanges friend codes with another DS. */
void PressFriendRegisterWireless(CenterScene *scene) {
    SetBoardScreen(scene, CENTER_LAYOUT_PAPER3);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, 0);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 1, 0);
    SlideToPage(scene, 0, gCenterStepShowWirelessRegistration, 1);
}
