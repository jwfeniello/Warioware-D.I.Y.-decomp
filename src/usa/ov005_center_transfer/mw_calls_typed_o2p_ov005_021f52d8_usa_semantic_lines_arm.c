/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseStoreSort ov005_021f52d8_usa_semantic_lines
#define SortStoreGames target_021f5310_a2
#define SetStoreShelfButtons target_021f5a68_a2
/* NAMES END */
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
