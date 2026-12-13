/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSourceObjectNameLabel ov017_021fe008_usa_UpdateSecondaryControlPair
#define SetControlVisibility target_0200ea20
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveWriteRecord target_021cb850
#define IsObjectSlotUsed target_02030964
#define GetObjectName target_02030f94
#define DrawSpriteText_020375f0 target_020375f0
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsSelectorObject; /* object to copy from (the selector object) */
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
int IsObjectSlotUsed(u8 *, int);
/* Returns the object's name (and terminates it). */
u8 *GetObjectName(u8 *, int);
void DrawSpriteText_020375f0(GraphicsWidget *, u8 *), SetControlVisibility(GraphicsWidget *, int);
}

/* Shows the name of the object to copy from (021a2ba4) in
 * sourceNameWidgets[1] (and shows [0] beside it) when the object is used;
 * hides both otherwise. */
extern "C" void ShowSourceObjectNameLabel(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveWriteRecord;
  if (IsObjectSlotUsed(*game, gGraphicsSelectorObject)) {
    DrawSpriteText_020375f0(&menu->sourceNameWidgets[SOURCE_NAME_LABEL], GetObjectName(*game, gGraphicsSelectorObject));
    SetControlVisibility(&menu->sourceNameWidgets[SOURCE_NAME_LABEL - 1], 1);
    SetControlVisibility(&menu->sourceNameWidgets[SOURCE_NAME_LABEL], 1);
  } else {
    SetControlVisibility(&menu->sourceNameWidgets[SOURCE_NAME_LABEL - 1], 0);
    SetControlVisibility(&menu->sourceNameWidgets[SOURCE_NAME_LABEL], 0);
  }
}
