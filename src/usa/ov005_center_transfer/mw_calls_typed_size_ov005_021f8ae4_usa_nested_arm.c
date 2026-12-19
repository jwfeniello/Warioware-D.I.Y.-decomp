/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelFriendName ov005_021f8ae4_usa_nested
#define SetOkFollowsKeyboard target_021f8598
#define UseKeyboardButtons target_021f8c80
#define SlideToPage target_021fbd50_a2040643304
#define SetFooterButton target_0220185c
#define HighlightControl target_02201a5c
#define CancelFriendName_data_022053e8 target_022053e8
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep137RunFriendListPage CancelFriendName_data_022053e8
extern SceneCallback gStep137RunFriendListPage[];
extern void SetOkFollowsKeyboard(CenterScene *, int);
extern void UseKeyboardButtons(CenterScene *, int);
extern void SlideToPage(CenterScene *, int, SceneCallback page, int first);
extern void SetFooterButton(CenterScene *, int, int, int);
extern void HighlightControl(CenterScene *, void *, int, int);

/* Back (or the keyboard's Cancel) on the friend's name: returns to the
 * friend roster. */
void CancelFriendName(CenterScene *scene) {
    UseKeyboardButtons(scene, 0);
    HighlightControl(scene, CENTER_FOOTER_BUTTON(scene, CENTER_BUTTON_BACK), 1, 0);
    SetOkFollowsKeyboard(scene, 0);
    SetFooterButton(scene, CENTER_BUTTON_OK, 0, 0);
    SlideToPage(scene, 0, gStep137RunFriendListPage[0], 0);
}
