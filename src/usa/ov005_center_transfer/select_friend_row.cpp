#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/main_data.h"

/* Entries of the callback table, by number. */
#define gStep153UnselectFriendRows SelectFriendRow_data_02205468
struct Screen;
typedef void (Screen::*Callback)();
extern "C" {
extern Callback gStep153UnselectFriendRows;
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
