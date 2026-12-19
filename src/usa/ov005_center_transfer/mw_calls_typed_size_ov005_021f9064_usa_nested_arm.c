/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelFriendCode ov005_021f9064_usa_nested
#define SetOkFollowsKeyboard target_021f8598
#define UseKeyboardButtons target_021f8c80
#define SlideToPage target_021fbd50_a2040643304
#define HighlightControl target_02201a5c
#define CancelFriendCode_data_022053a0 target_022053a0
/* NAMES END */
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
