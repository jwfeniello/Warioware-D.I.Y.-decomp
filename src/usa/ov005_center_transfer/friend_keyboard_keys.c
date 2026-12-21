#include "wwdiy/center_exchange.h"

 GetTransferHolder();
 Transfer_DeleteFriend();
 ResetKeyboardResult();
 SaveFriendRoster();
 ShowFriendButtons();
 ShowFriendHint();
 UseKeyboardButtons();
 target_021fee74();                     /* DrawFriendList */
 CopyFriendFlags();
extern int gCenterFriendRow;
extern int gCenterFriendPage;
extern signed char gCenterFriendsChanged;

/* Once the friend's name page has slid in, the keyboard's own OK and Cancel
 * take over from the footer's buttons. */
void ShowFriendNameKeys(CenterScene *scene) {
    UseKeyboardButtons(scene, 1);
}

/* After an error about the friend code: the keyboard accepts OK again. */
void ReopenCodeKeyboard(CenterScene *scene) {
    ResetKeyboardResult(scene->keyboard);
}

/* Deletes the selected friend (Transfer_DeleteFriend empties the entry),
 * saves the roster and draws the page again. */
void DeleteFriend(CenterScene *scene) {
    Transfer_DeleteFriend(GetTransferHolder(), gCenterFriendRow + (gCenterFriendPage * 5));
    CopyFriendFlags(scene);
    gCenterFriendsChanged = 1;
    SaveFriendRoster(scene);
    target_021fee74(scene, 1);
    ShowFriendButtons(scene);
    ShowFriendHint(scene);
}

/* The same as the first function, for the friend code page. */
void ShowFriendCodeKeys(CenterScene *scene) {
    UseKeyboardButtons(scene, 1);
}

/* Whether the player is in the Warehouse of Nintendo WFC. */
int IsInWarehouse(CenterScene *scene) {
    if ((scene->inWarehouse != 0) && (scene->connection == CENTER_CONNECTION_WFC) && (scene->wfcChoice == CENTER_WFC_WAREHOUSE)) {
        return 1;
    }
    return 0;
}
