typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
/* Returns the object's name (and terminates it). */
u8 *GetObjectName(u8 *, int);
void DrawSpriteText_020375f0(GraphicsWidget *, u8 *);
}

/* Shows the chosen object's name in slideWidgets[2] (and shows [1]
 * beside it) when the object is used; hides both otherwise. */
extern "C" void ShowObjectNameLabel(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveWriteRecord;
  if (IsObjectSlotUsed(*game, gGraphicsMenuObject)) {
    DrawSpriteText_020375f0(&menu->slideWidgets[OBJECT_NAME_LABEL], GetObjectName(*game, gGraphicsMenuObject));
    SetControlVisibility(&menu->slideWidgets[OBJECT_NAME_LABEL - 1], 1);
    SetControlVisibility(&menu->slideWidgets[OBJECT_NAME_LABEL], 1);
  } else {
    SetControlVisibility(&menu->slideWidgets[OBJECT_NAME_LABEL - 1], 0);
    SetControlVisibility(&menu->slideWidgets[OBJECT_NAME_LABEL], 0);
  }
}
