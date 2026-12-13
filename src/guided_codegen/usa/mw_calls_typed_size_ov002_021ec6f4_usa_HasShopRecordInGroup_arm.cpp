/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HasItemInRow ov002_021ec6f4_usa_HasShopRecordInGroup
#define gSaveManager target_021a2d24
#define GetItemStatus target_0202a48c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/save.h"

extern "C" {
extern u8 gSaveManager[];
int GetItemStatus(u8 *, int, int);
}

/* Whether any built-in item of row `row` (18 items) of kind `kind` in
 * `save` (gSaveManager when null) has a nonzero status; 1 when `check` is
 * 0. The scene is not used. */
extern "C" int HasItemInRow(void *scene, int kind, int check, int row, u8 *save) {
  if (!save)
    save = gSaveManager;
  if (!check)
    return 1;
  int begin = row * SAVE_ITEM_ROW;
  for (int i = 0; i < SAVE_ITEM_ROW; i++) {
    if (GetItemStatus(save, kind, begin + i))
      return 1;
  }
  return 0;
}
