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
