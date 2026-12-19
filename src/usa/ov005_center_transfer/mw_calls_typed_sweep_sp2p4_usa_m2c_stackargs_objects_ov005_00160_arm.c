/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartReturnToShelf ov005_021e7a80_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define ShowStockingShelf ov005_021e7d68_usa_m2c_stackargs_objects_sweep_sp2p4_both
#define EndWiiConnection ov005_021e86fc_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define HighlightWiiCard ov005_021e8788_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetFooterButton target_0220185c
#define gCenterStepReturnToExchangeShelfStep target_02205d40
#define gCenterStepDoNothing_2 target_02205e70
#define gCenterStepReturnToConnectMenuFromWii target_02205f28
#define gCenterStepResetWiiCards target_02205ea8
#define ReplaceBoxChoiceByShelf target_021e6ce8
#define CloseDelivery target_021fb6cc
#define StartPlainStep target_021fc0dc
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define StartCenterFadeIn target_02202800
#define gNoCallback target_020bfc00
#define StopWatchingLink target_021fff00
#define RememberShelfSelection target_021fce5c
#define OpenShelf target_021fcbf4
#define SelectKindTab target_021fce78
#define CloseLinkThen target_021ffb5c
#define SelectControl target_02201b00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnToExchangeShelfStep;
extern SceneCallback gCenterStepDoNothing_2;
extern SceneCallback gCenterStepReturnToConnectMenuFromWii;
extern SceneCallback gCenterStepResetWiiCards;
#define kReturnToExchangeShelfStep gCenterStepReturnToExchangeShelfStep  /* 021e7aa4 */
#define kDoNothing_021e7e9c gCenterStepDoNothing_2  /* 021e7e9c */
#define kConfirmStocking gCenterSteps[473]  /* 021e7ea0 */
#define kReturnToConnectMenuFromWii gCenterStepReturnToConnectMenuFromWii  /* 021e87f8 */
#define kResetWiiCards gCenterStepResetWiiCards  /* 021e8744 */
void ReplaceBoxChoiceByShelf();

/* Dark after a request was answered: takes the delivery off, then
 * ReturnToExchangeShelf. */
void StartReturnToShelf(CenterScene *scene) {
    CloseDelivery(scene);
    StartPlainStep(scene, kReturnToExchangeShelfStep);
}

/* A product has arrived from the partner: the own shelf of its kind, the
 * product in the hand. "Pick a place to stock it.", only "OK" works. */
void ShowStockingShelf(CenterScene *scene) {
    CloseDelivery(scene);
    ReplaceBoxChoiceByShelf(scene);
    StartCenterFadeIn(scene, gNoCallback);
    StartPlainStep(scene, kDoNothing_021e7e9c);
    StopWatchingLink(scene);
    RememberShelfSelection(scene);
    OpenShelf(scene, 1U, 1, scene->productKind, -1);
    SelectKindTab(scene, scene->productKind, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_BACK, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_SEND, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_REQUEST, 0, 1);
    scene->footerCallbacks[CENTER_BUTTON_OK] = kConfirmStocking;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
    ShowHint(scene, GetMessageString(gMessageBank, CENTER_MESSAGE(0x1F)), 0);
}

/* "End connection with Wii?" answered yes. */
void EndWiiConnection(CenterScene *scene) {
    CloseLinkThen(scene, kReturnToConnectMenuFromWii);
}

/* A card of the Wii menu is chosen (wiiChoice): the red frame, and
 * "Receiving a shipment from Wii console." or "Sending a shipment to Wii
 * console." */
void HighlightWiiCard(CenterScene *scene, int card) {
    int choice;
    int message;

    choice = scene->wiiChoice;
    message = 0;
    switch (choice) {
    case CENTER_WII_RECEIVE:
        message = CENTER_MESSAGE(0x35);
        break;
    case CENTER_WII_SHIP:
        message = CENTER_MESSAGE(0x37);
        break;
    }
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
    SelectControl(scene, (MenuSprite *)card, kResetWiiCards);
}
