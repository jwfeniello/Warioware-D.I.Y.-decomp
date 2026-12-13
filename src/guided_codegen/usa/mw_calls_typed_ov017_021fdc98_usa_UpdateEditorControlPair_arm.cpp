/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowObjectNameLabel ov017_021fdc98_usa_UpdateEditorControlPair
#define SetControlVisibility target_0200ea20
#define gGraphicsMenuObject target_021a2c64
#define gSaveWriteRecord target_021cb850
#define IsObjectSlotUsed target_02030964
#define GetObjectName target_02030f94
#define DrawSpriteText_020375f0 target_020375f0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
int IsObjectSlotUsed(u8 *, int);
/* Returns the object's name (and terminates it). */
u8 *GetObjectName(u8 *, int);
void DrawSpriteText_020375f0(GraphicsWidget *, u8 *), SetControlVisibility(GraphicsWidget *, int);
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
