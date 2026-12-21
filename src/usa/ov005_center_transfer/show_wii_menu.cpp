#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kAskEndWiiConnection gCenterSteps[460]  /* 021e8650 */
#define kConfirmWiiMenu gCenterSteps[463]  /* 021e8714 */
#define kReturnToConnectMenuFromWii gCenterSteps[472]  /* 021e87f8 */
extern "C" void ResetWiiCards(CenterScene *), HighlightWiiCard(CenterScene *, MenuSprite *card);

/* Page: connected with a Wii; the cards "Ship" and "Receive". Entering it
 * chooses "Receive". */
extern "C" void ShowWiiMenu(CenterScene *scene, int show, int enter, int moving) {
  if (moving)
    return;
  if (show) {
    scene->heading = CENTER_HEADING_WII;
    DrawBoardHeading(scene);
    SetSignalShown(scene, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_BACK] = kAskEndWiiConnection;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_OK] = kConfirmWiiMenu;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    SetSelectionMarkShape(scene, 0);
    if (enter) {
      scene->wiiChoice = CENTER_WII_RECEIVE;
      WithdrawSentCommand(scene->link);
    }
    SetBoardScreen(scene, 2);
    SetControlVisibility(&scene->boardList, 1);
    WatchLink(scene, 1, 1, kReturnToConnectMenuFromWii);
  }
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_SHIP), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_RECEIVE), show);
  ResetWiiCards(scene);
  if (show) {
    int card = CENTER_CARD_SHIP;
    int choice = scene->wiiChoice;
    if (choice == CENTER_WII_SHIP)
      card = CENTER_CARD_SHIP;
    else if (choice == CENTER_WII_RECEIVE)
      card = CENTER_CARD_RECEIVE;
    HighlightWiiCard(scene, CENTER_CARD_SPRITE(scene, card));
  }
}
