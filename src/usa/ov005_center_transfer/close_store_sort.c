#include "wwdiy/center.h"
extern unsigned char gCenterWork[];
extern void SortStoreGames(CenterScene *, int sort);
extern void SetStoreShelfButtons(void *, int);

/* A field of the store, addressed through bytes (the order of the two loads
 * depends on it). */
#define SORT_FIELD(field) (*(int *)((unsigned char *)(*(int *)gCenterWork) + OFFSET_OF(CenterWork, store.field)))

/* OK in the window "Game Sorting": the buttons work again, and the shelf is
 * sorted anew when another order was chosen. */
void CloseStoreSort(CenterScene *scene)
{
  SetStoreShelfButtons(scene,1);
  if (SORT_FIELD(sort) == SORT_FIELD(sortChoice)) {
    return;
  }
  SortStoreGames(scene,*(int *)((*(int *)gCenterWork) + OFFSET_OF(CenterWork, store.sortChoice)));
  return;
}
