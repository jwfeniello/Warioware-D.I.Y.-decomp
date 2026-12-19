/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowFriendNameKeys ov005_021f8c70_usa_m2c
#define ReopenCodeKeyboard ov005_021f93dc_usa_m2c
#define DeleteFriend ov005_021f8528_usa_m2c
#define ShowFriendCodeKeys ov005_021f93f0_usa_m2c
#define IsInWarehouse ov005_021fa288_usa_m2c
#define Transfer_ProcessStateUpdate target_020266d4
#define UseKeyboardButtons target_021f8c80
#define GetTransferContext_020263b8 target_020263b8
#define ResetKeyboardResult target_0203b330
#define SaveFriendRoster target_021f8284
#define ShowFriendButtons target_021f8304
#define ShowFriendHint target_021f84b0
#define CopyFriendFlags target_021ffffc
/* NAMES END */
#include "wwdiy/center_exchange.h"

 GetTransferContext_020263b8();
 Transfer_ProcessStateUpdate();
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

/* Deletes the selected friend (Transfer_ProcessStateUpdate empties the entry),
 * saves the roster and draws the page again. */
void DeleteFriend(CenterScene *scene) {
    Transfer_ProcessStateUpdate(GetTransferContext_020263b8(), gCenterFriendRow + (gCenterFriendPage * 5));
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
