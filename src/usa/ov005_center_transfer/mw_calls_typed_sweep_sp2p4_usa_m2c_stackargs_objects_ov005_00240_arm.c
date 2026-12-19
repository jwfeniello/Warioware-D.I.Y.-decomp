/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WaitForShippingEnd ov005_021ea154_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define HighlightWfcCard ov005_021ea6ac_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define gCenterStepReturnToWiiShipShelf target_02205be8
#define gCenterStepResetWfcCards target_02205ba8
#define IsDeliveryPastEnd target_021fafc0
#define IsScreenShown target_0220286c
#define EndDelivery target_021faf08
#define SetSelectionMarkShape target_022025a8
#define ShowHint target_021fc71c
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SelectControl target_02201b00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern SceneCallback gCenterStepReturnToWiiShipShelf;
extern SceneCallback gCenterStepResetWfcCards;
#define kReturnToWiiShipShelf gCenterStepReturnToWiiShipShelf  /* 021ea190 */
#define kResetWfcCards gCenterStepResetWfcCards  /* 021ea668 */

/* Step, shipping: the carrier is home and no fade runs; takes the delivery
 * off the top screen and shows the shelf again. */
void WaitForShippingEnd(CenterScene *scene) {
    if (IsDeliveryPastEnd(scene) == 0) {
        return;
    }
    if (IsScreenShown(scene) == 0) {
        return;
    }
    EndDelivery(scene, kReturnToWiiShipShelf);
}

/* A card of the Wi-Fi menu is chosen (wfcChoice): its red frame (the two
 * settings have the small one) and its text:
 *   "This is where to store products so your friends can easily get to them."
 *   "You can receive new games and enter design challenges!"
 *   "You can change Nintendo WFC settings."
 *   "You can change settings for your friend roster used in the Warehouse." */
void HighlightWfcCard(CenterScene *scene, MenuSprite *card) {
    int message;
    unsigned int choice;
    unsigned int frame;

    choice = scene->wfcChoice;
    frame = 0;
    message = 0;
    switch (choice) {
    default:
        break;
    case CENTER_WFC_WAREHOUSE:
        message = CENTER_MESSAGE(0x30);
        break;
    case CENTER_WFC_STORE:
        message = CENTER_MESSAGE(0x33);
        break;
    case CENTER_WFC_SETTINGS:
        message = CENTER_MESSAGE(0x31);
        frame = 2;
        break;
    case CENTER_WFC_FRIENDS:
        message = CENTER_MESSAGE(0x32);
        frame = 2;
        break;
    }
    SetSelectionMarkShape(scene, frame);
    ShowHint(scene, GetMessageString(gMessageBank, message), 0);
    SelectControl(scene, card, kResetWfcCards);
}
