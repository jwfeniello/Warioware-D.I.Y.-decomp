/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGraphicsEditLocked ov017_021f5f7c_usa_CheckGraphicsToolRestriction
#define gSaveManagerHigh target_021cad24
#define gEditLock target_021a2c24
#define gGraphicsEditTarget target_021a2c94
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditFrame target_021a2c88
/* NAMES END */

typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gEditLock; /* edit lock: 1 everything, 2 per item */
extern int gGraphicsEditTarget; /* enum GraphicsEditTarget */
extern int gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame; /* object, animation, frame or record slot */
extern GraphicsAppState gSaveManagerHigh;
}

#define EDIT_LOCK_ALL 1
#define EDIT_LOCK_ITEMS 2
/* Lock bytes in the microgame data. */
#define GAME_BACKGROUND_LOCK 0x3100
#define GAME_RECORD_SLOT_LOCKS 0x3104   /* one per record slot */
#define GAME_ANIMATION_LOCKS 0xB90B     /* [object][animation], 4 per object */

/* Returns 1 when the picture being edited may not be changed: everything
 * is locked, or items are locked one by one and the lock byte of this
 * background, object animation or record slot is set. */
extern "C" int IsGraphicsEditLocked(GraphicsEditor *editor) {
  if (gEditLock == EDIT_LOCK_ALL)
    return 1;
  if (gEditLock == EDIT_LOCK_ITEMS) {
    switch (gGraphicsEditTarget) {
    case GRAPHICS_EDIT_BACKGROUND:
      if (gSaveManagerHigh.game[GAME_BACKGROUND_LOCK])
        return 1;
      break;
    case GRAPHICS_EDIT_OBJECT:
      if ((gSaveManagerHigh.game + gGraphicsEditObject * 4 +
           gGraphicsEditAnimation)[GAME_ANIMATION_LOCKS])
        return 1;
      break;
    case GRAPHICS_EDIT_RECORD_SLOT:
      if ((gSaveManagerHigh.game + gGraphicsEditFrame)[GAME_RECORD_SLOT_LOCKS])
        return 1;
      break;
    }
  }
  return 0;
}
