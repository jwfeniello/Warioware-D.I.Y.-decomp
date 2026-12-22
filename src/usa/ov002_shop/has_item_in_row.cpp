typedef unsigned char u8;
#include "wwdiy/save.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"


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
