#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep128RunFriendNamePage CancelFriendCode_data_022053a0
extern SceneCallback gStep128RunFriendNamePage[];
extern void SetOkFollowsKeyboard(CenterScene *, int);
extern void UseKeyboardButtons(CenterScene *, int);
extern void SlideToPage(CenterScene *, int, SceneCallback page, int first);
extern void HighlightControl(CenterScene *, void *, int, int);

/* Back (or Cancel) on the friend code: returns to the friend's name. */
void CancelFriendCode(CenterScene *scene) {
    UseKeyboardButtons(scene, 0);
    HighlightControl(scene, CENTER_FOOTER_BUTTON(scene, CENTER_BUTTON_BACK), 1, 0);
    SetOkFollowsKeyboard(scene, 0);
    SlideToPage(scene, 0, gStep128RunFriendNamePage[0], 0);
}
