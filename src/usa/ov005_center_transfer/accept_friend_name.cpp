#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep136RunFriendListPage AcceptFriendName_data_022053e0
#define gStep135RunFriendCodePage AcceptFriendName_data_022053d8
extern "C" {
extern int gCenterFriendPage, gCenterFriendRow;
extern CenterWork *gCenterWork;
extern unsigned char gCenterFriendsChanged;
extern SceneCallback gStep136RunFriendListPage, gStep135RunFriendCodePage;
void UseKeyboardButtons(CenterScene *, int),
    HighlightControl(CenterScene *, void *, int, int),
    SetOkFollowsKeyboard(CenterScene *, int), GetKeyboardResult(Keyboard *, unsigned char *, int),
    GetTransferHolder(), MI_CpuCopy8(unsigned char *, unsigned char *, int),
    SlideToPage(CenterScene *, int, SceneCallback page, int first);
int strcmp(unsigned char *, unsigned char *);
}

/* OK on the friend's name. The name of a registered friend is changed in the
 * roster at once; for a new friend the page for the friend code follows. */
extern "C" void AcceptFriendName(CenterScene *scene) {
  UseKeyboardButtons(scene, 0);
  HighlightControl(scene, CENTER_FOOTER_BUTTON(scene, CENTER_BUTTON_OK), 1, 0);
  SetOkFollowsKeyboard(scene, 0);
  GetKeyboardResult(scene->keyboard, CENTER_WIFI->typedName, 0);
  GetTransferHolder();
  int friendIndex = gCenterFriendRow + CENTER_FRIEND_PAGE * gCenterFriendPage;
  unsigned char *work = (unsigned char *)gCenterWork;
  if (((CenterWifiWork *)(work + friendIndex))->friendUsed[0]) {
#define WORK ((CenterWifiWork *)work)
    if (strcmp(WORK->typedName, work + CENTER_FRIEND_NAMES_OFFSET + SAVE_NAME_BYTES * friendIndex)) {
      MI_CpuCopy8(WORK->typedName, work + CENTER_FRIEND_NAMES_OFFSET + SAVE_NAME_BYTES * friendIndex,
                 SAVE_NAME_BYTES);
      gCenterFriendsChanged = 1;
    }
    SlideToPage(scene, 0, gStep136RunFriendListPage, 0);
  } else
    SlideToPage(scene, 0, gStep135RunFriendCodePage, 1);
}
