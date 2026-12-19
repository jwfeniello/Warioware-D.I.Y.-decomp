/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFriendPage ov005_021ff318_usa_stack_layout
#define UnselectFriendPages target_021fecd8
#define HighlightControl target_02201a5c
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef int s32;
extern s32 gCenterFriendRow;
extern s32 gCenterFriendPage;
void UnselectFriendPages(CenterScene *);
void target_021fee74(CenterScene *, s32 roster);       /* DrawFriendList */
void HighlightControl(CenterScene *, void *, s32, s32);

/* A tab of the friend list was touched: shows that page of five friends, with
 * the first one selected. Returns 0 if it is the page shown. */
s32 SelectFriendPage(CenterScene *scene, s32 tab, s32 roster) {
  s32 i;
  s32 page;
  page = 0;
  for (i = 0; i < 10; i++) {
    if (tab == ((i * (s32)sizeof(MenuSprite)) + (s32)scene->friendPageTabs)) {
      page = i;
      break;
    }
  }
  if (page == gCenterFriendPage) {
    return 0;
  }
  gCenterFriendPage = page;
  gCenterFriendRow = -1;
  UnselectFriendPages(scene);
  HighlightControl(scene, (void *)tab, 1, 1);
  target_021fee74(scene, roster);
  return 1;
}
