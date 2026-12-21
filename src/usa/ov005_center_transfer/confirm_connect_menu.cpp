#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kShowConnectMenu gCenterSteps2[58]  /* 021e4690 */
#define kShowPartnerList gCenterSteps2[57]  /* 021e527c */
#define kShowWfcMenu gCenterSteps[245]  /* 021ea2b8 */
extern "C" void SearchForWii(CenterScene *);

/* "OK" of the first menu: searches for a Wii, or slides to the partner list
 * (DS) or the Wi-Fi menu. */
extern "C" void ConfirmConnectMenu(CenterScene *scene) {
  SceneCallback page = kShowConnectMenu;
  switch (scene->connection) {
  case CENTER_CONNECTION_WII:
    SearchForWii(scene);
    return;
  case CENTER_CONNECTION_DS:
    page = kShowPartnerList;
    break;
  case CENTER_CONNECTION_WFC:
    page = kShowWfcMenu;
    break;
  }
  SetBoardScreen(scene, 2);
  SetFooterButton(scene, CENTER_BUTTON_LEAVE, 0, 0);
  SetFooterButton(scene, CENTER_BUTTON_NOTICE, 0, 0);
  SlideToPage(scene, 0, page, 1);
}
