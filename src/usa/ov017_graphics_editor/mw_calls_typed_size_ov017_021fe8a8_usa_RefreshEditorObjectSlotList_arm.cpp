/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSourceObjectButtons ov017_021fe8a8_usa_RefreshEditorObjectSlotList
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gSaveManagerHigh target_021cad24
#define gGraphicsSelectorObject target_021a2ba4
#define gGraphicsMenuObject target_021a2c64
#define IsObjectSlotUsed target_02030964
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject; /* object to copy from */
extern int gGraphicsMenuObject; /* object chosen on the object screen */
int IsObjectSlotUsed(u8 *, int);
void SetEntryAnimation(GraphicsWidget *, int, int), SetControlVisibility(GraphicsWidget *, int),
    PlaceDisplayObjectAt(GraphicsWidget *, GraphicsWidget *);
}

#define MICROGAME_OBJECTS 15

/* Refreshes the object buttons of the animation source selector: a used
 * object's button is shown normally and can be touched unless it is the
 * object being edited (021a2c64); the cursor is on the object to copy
 * from (021a2ba4). Unused objects get animation 1 (probably greyed) and
 * cannot be touched. */
extern "C" void RefreshSourceObjectButtons(GraphicsObjectMenu *menu) {
  SetControlVisibility(&menu->objectWidgets[OBJECT_CURSOR], 0);
  for (int i = 0; i < MICROGAME_OBJECTS; i++) {
    GraphicsWidget *widget = &menu->objectWidgets[i];
    if (IsObjectSlotUsed(gSaveManagerHigh.game, i)) {
      if (gGraphicsSelectorObject == i) {
        PlaceDisplayObjectAt(&menu->objectWidgets[OBJECT_CURSOR], widget);
        SetControlVisibility(&menu->objectWidgets[OBJECT_CURSOR], 1);
      }
      SetEntryAnimation(widget, 0, 0);
      widget->touchDisabled = (gGraphicsMenuObject == i);
    } else {
      SetEntryAnimation(widget, 1, 0);
      widget->touchDisabled = 1;
    }
  }
}
