/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFriendRow ov005_021f7ecc_usa_SelectTransferListWidget
#define SelectControl target_02201b00
#define ShowFriendButtons target_021f8304
#define ShowFriendHint target_021f84b0
#define SelectFriendRow_data_02205468 target_02205468
/* NAMES END */
#include "wwdiy/center_exchange.h"

/* Entries of the callback table, by number. */
#define gStep153UnselectFriendRows SelectFriendRow_data_02205468
struct Screen;
typedef void (Screen::*Callback)();
extern "C" {
extern Callback gStep153UnselectFriendRows;
extern int gCenterFriendRow;
void SelectControl(CenterScene *, MenuSprite *, Callback),
    ShowFriendButtons(CenterScene *), ShowFriendHint(CenterScene *);
}

/* Press handler of the five name bars of the friend roster: selects the
 * friend touched, then shows the buttons and the hint that fit the entry. */
extern "C" void SelectFriendRow(CenterScene *scene, MenuSprite *touched) {
  int row = -1;
  for (int i = 0; i < CENTER_FRIEND_PAGE; ++i) {
    if (touched == &scene->friendRows[i]) {
      row = i;
      break;
    }
  }
  if (row < 0 || row == gCenterFriendRow)
    return;
  gCenterFriendRow = row;
  SelectControl(scene, touched, gStep153UnselectFriendRows);
  ShowFriendButtons(scene);
  ShowFriendHint(scene);
}
