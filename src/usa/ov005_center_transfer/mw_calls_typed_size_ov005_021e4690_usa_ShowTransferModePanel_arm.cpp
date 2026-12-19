/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowConnectMenu ov005_021e4690_usa_ShowTransferModePanel
#define SetFooterButton target_0220185c
#define SelectConnectCard target_021e4b50
#define SetControlVisibility target_0200ea20
#define ResetConnectCards target_021e4b0c
#define ShowWirelessMark target_02201c10
#define DrawBoardHeading target_021fb9c4
#define ShowHint target_021fc71c
#define IsScreenShown target_0220286c
#define SetSelectionMarkShape target_022025a8
#define SetBoardScreen target_021fa784
#define StopWatchingLink target_021fff00
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kConfirmConnectMenu gCenterSteps2[60]  /* 021e49f4 */
#define kOpenWirelessNotice gCenterSteps2[59]  /* 021e4ac0 */
extern "C" {
void ResetConnectCards(CenterScene *),
    SelectConnectCard(CenterScene *, MenuSprite *card, int connection, int message);
}

/* Page: the first menu, "Connect with...?", with the cards Wii, DS and WFC.
 * Opening it puts the red frame on the card chosen last and hides every
 * button but the globe, "OK" and the notice. */
extern "C" void ShowConnectMenu(CenterScene *scene, int show, int enter, int moving) {
  if (moving)
    return;
  if (show) {
    scene->heading = CENTER_HEADING_CONNECT;
    DrawBoardHeading(scene);
    ShowHint(scene, target_022082b0, 0);
    int now = enter || !IsScreenShown(scene);
    SetFooterButton(scene, CENTER_BUTTON_LEAVE, 1, now);
    SetFooterButton(scene, CENTER_BUTTON_BACK, 0, 1);
    SetFooterButton(scene, CENTER_BUTTON_OK, 1, now);
    SetFooterButton(scene, CENTER_BUTTON_SEND, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_REQUEST, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_SHIP, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_RECEIVE, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_DELETE, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_CHANGE, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_CODE, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_REGISTER_WIRELESS, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_STAMP_OK, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_NOTICE, 1, now);
    SetFooterButton(scene, CENTER_BUTTON_NEXT, 0, now);
    SetFooterButton(scene, CENTER_BUTTON_PREVIOUS, 0, now);
    scene->footerCallbacks[CENTER_BUTTON_OK] = kConfirmConnectMenu;
    scene->footerCallbacks[CENTER_BUTTON_NOTICE] = kOpenWirelessNotice;
    SetSelectionMarkShape(scene, 0);
    ShowWirelessMark(scene, 0, CENTER_CARD_SPRITE(scene, CENTER_CARD_WII), 0);
    ShowWirelessMark(scene, 1, CENTER_CARD_SPRITE(scene, CENTER_CARD_DS), 0);
    SetBoardScreen(scene, *(int *)scene->boardList.motion <= 0 ? 2 : 3);
    SetControlVisibility(&scene->boardList, 1);
    StopWatchingLink(scene);
  }
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WII), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_DS), show);
  SetControlVisibility(CENTER_CARD_SPRITE(scene, CENTER_CARD_WFC), show);
  ResetConnectCards(scene);
  if (show) {
    int connection = scene->connection;
    scene->connection = -1;
    switch (connection) {
    case CENTER_CONNECTION_WII:
      SelectConnectCard(scene, CENTER_CARD_SPRITE(scene, CENTER_CARD_WII), CENTER_CONNECTION_WII, CENTER_MESSAGE(0x1D));
      break;
    case CENTER_CONNECTION_DS:
      SelectConnectCard(scene, CENTER_CARD_SPRITE(scene, CENTER_CARD_DS), CENTER_CONNECTION_DS, CENTER_MESSAGE(0x1B));
      break;
    case CENTER_CONNECTION_WFC:
      SelectConnectCard(scene, CENTER_CARD_SPRITE(scene, CENTER_CARD_WFC), CENTER_CONNECTION_WFC, CENTER_MESSAGE(0x1C));
      break;
    }
  }
}
