#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepShowConnectMenu_5;
#define kShowConnectMenu gCenterStepShowConnectMenu_5  /* 021e4690 */
extern "C" {
extern int gCenterEntry, gCenterCrateKind, gCenterCrateSlot, gCenterFriendRow, gCenterFriendPage;
extern unsigned char gGameApp[], gCenterFriendsChanged, gCenterUserDataChanged;
extern CenterWork *gCenterWork;
/* the friend data in the save: the player's own record, the friends, their
 * names */
extern unsigned char target_021a2d80[], target_021a2dc0[], target_021a2dcc[], target_021a3024[],
    gSaveRecord2000[];
void MI_CpuCopy8(void *source, void *destination, unsigned size), LoadCenterScreen(CenterScene *),
    ShowWirelessNotice(CenterScene *scene, int onEntry);
}
/* gSaveRecord2000: 2 once the Wireless Communication Notice was read. */
#define SAVE_NOTICE_READ 0xb1f

/* CCenter's virtual slot 2, run when the Center is opened from the main
 * menu: takes the friends from the save, builds the screen and shows the
 * first menu with the DS card chosen, under the Wireless Communication
 * Notice on the first visit. */
extern "C" void StartCenterScene(CenterScene *scene) {
  gCenterEntry = CENTER_ENTRY_START;
  gGameApp[30] = 0;
  gCenterCrateKind = 0;
  gCenterCrateSlot = 0;
  gCenterFriendRow = 0;
  gCenterFriendPage = 0;
  gCenterFriendsChanged = 0;
  gCenterUserDataChanged = 0;
  MI_CpuCopy8(target_021a2d80, gCenterWork->userData, 64);
  MI_CpuCopy8(target_021a2dc0, gCenterWork->userData + 0x4C, 12);
  MI_CpuCopy8(target_021a2dcc, gCenterWork->friends, sizeof(gCenterWork->friends));
  MI_CpuCopy8(target_021a3024, gCenterWork->friendNames, sizeof(gCenterWork->friendNames));
  for (unsigned i = 0; i < CENTER_FRIENDS; ++i)
    gCenterWork->friendNames[i][SAVE_NAME_BYTES - 1] = 0;
  LoadCenterScreen(scene);
  scene->topLayout = 3;
  SetTopScreen(scene, 1);
  SetBoardScreen(scene, 2);
  scene->connection = CENTER_CONNECTION_DS;
  SetPage(scene, kShowConnectMenu, 1);
  if (gSaveRecord2000[SAVE_NOTICE_READ] != 2)
    ShowWirelessNotice(scene, 1);
  StartCenterFadeIn(scene, gNoCallback);
}
