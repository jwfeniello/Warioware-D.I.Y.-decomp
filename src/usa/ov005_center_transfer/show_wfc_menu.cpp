#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReturnToConnectMenuFromWfc gCenterSteps[391]  /* 021ea4cc */
#define kConfirmWfcMenu gCenterSteps[390]  /* 021ea54c */
extern "C" void ResetWfcCards(CenterScene *),
    HighlightWfcCard(CenterScene *, MenuSprite *card);

/* Page: the menu "Nintendo Wi-Fi Connection" with the cards Warehouse,
 * NinSoft Store, WFC Settings and Friend Settings; the first three have the
 * mark of an internet connection. */
extern "C" void ShowWfcMenu(CenterScene *scene, int show, int enter, int moving) {
  if (moving)
    return;
  if (show) {
    scene->heading = CENTER_HEADING_WFC;
    DrawBoardHeading(scene);
    scene->footerCallbacks[CENTER_BUTTON_BACK] = kReturnToConnectMenuFromWfc;
    SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 0);
    scene->footerCallbacks[CENTER_BUTTON_OK] = kConfirmWfcMenu;
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, 0);
    if (!IsScreenShown(scene)) {
      SetFooterButton(scene, CENTER_BUTTON_BACK, 1, 1);
      SetFooterButton(scene, CENTER_BUTTON_OK, 1, 1);
    }
    SetSelectionMarkShape(scene, 0);
    if (enter)
      scene->wfcChoice = CENTER_WFC_WAREHOUSE;
    SetBoardScreen(scene, 2);
    SetTopScreen(scene, 1);
    ShowWirelessMark(scene, 0, CENTER_CARD_SPRITE(scene, CENTER_CARD_WAREHOUSE), 1);
    ShowWirelessMark(scene, 1, CENTER_CARD_SPRITE(scene, CENTER_CARD_STORE), 1);
    ShowWirelessMark(scene, 2, CENTER_CARD_SPRITE(scene, CENTER_CARD_WFC_SETTINGS), 1);
    scene->inWarehouse = 0;
  }
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WAREHOUSE), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_STORE), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WFC_SETTINGS), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_FRIEND_SETTINGS), show);
  ResetWfcCards(scene);
  if (show) {
    int card = CENTER_CARD_WAREHOUSE;
    switch (scene->wfcChoice) {
    case CENTER_WFC_WAREHOUSE:
      card = CENTER_CARD_WAREHOUSE;
      break;
    case CENTER_WFC_STORE:
      card = CENTER_CARD_STORE;
      break;
    case CENTER_WFC_SETTINGS:
      card = CENTER_CARD_WFC_SETTINGS;
      break;
    case CENTER_WFC_FRIENDS:
      card = CENTER_CARD_FRIEND_SETTINGS;
      break;
    }
    HighlightWfcCard(scene, CENTER_CARD_SPRITE(scene, card));
  }
}
