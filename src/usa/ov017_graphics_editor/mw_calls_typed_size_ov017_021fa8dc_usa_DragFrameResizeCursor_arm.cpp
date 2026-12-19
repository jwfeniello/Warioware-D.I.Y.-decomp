/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DragFrameResizeCursor ov017_021fa8dc_usa_DragFrameResizeCursor
#define gKeyInput target_020c975c
#define gTouchInput target_020c97d8
#define GetObjectSize target_02030fec
#define GetTouchHistoryEntry target_02005950
#define ClampShort_021faa54 target_021faa54
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsSelectorObject target_021a2ba4
#define RenderResizedFramePreview target_021fde64
#define PlaySoundOnce target_02005bbc
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

/* Key input (data_020c975c, see docs/microgame_editor.md). */
typedef struct KeyInput {
  int held;               /* 0x00 keys held */
  int pad4;
  int repeated;           /* 0x08 keys pressed, repeating while held */
  u8 pad0C[0x78 - 0x0C];
  u8 reading;             /* 0x78 nonzero while keys are read */
} KeyInput;
#define KEY_A 0x001
#define KEY_B 0x002
#define KEY_RIGHT 0x010
#define KEY_LEFT 0x020
#define KEY_UP 0x040
#define KEY_DOWN 0x080
#define KEY_R 0x100
#define KEY_L 0x200
#define KEY_X 0x400
#define KEY_Y 0x800

/* An entry of the touch history (data_020c97d8). */
struct Point {
  unsigned short x, y;
};
extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern KeyInput gKeyInput;
extern u8 gTouchInput[];
extern int gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern int gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
u8 GetObjectSize(u8 *, int); /* object size 0-3 */
volatile Point *GetTouchHistoryEntry(u8 *, int);
void ClampShort_021faa54(short *, short, short);
void RenderResizedFramePreview(GraphicsObjectMenu *, int), PlaySoundOnce(GraphicsSound *, int);
}

#define SOUND_DRAG 47

/* Touch drag handler of the resize cursor (table entries 91 and 92):
 * while the cursor is held, moves its origin to the touch point relative
 * to where it was grabbed, snapped to 8 px while L or R is held and
 * clamped to +-(dest + 2 + source) * 8 px. When the destination object is
 * the larger one the resize frame moves with it. Redraws the resized
 * preview and plays the drag sound once. */
extern "C" void DragFrameResizeCursor(GraphicsObjectMenu *menu,
                                                         GraphicsWidget *cursor) {
  if (cursor->held) {
    u8 **game = &gSaveManagerHigh.game;
    int dest = GetObjectSize(*game, gGraphicsMenuObject);
    int source = GetObjectSize(*game, gGraphicsSelectorObject);
    int touch = cursor->touchIndex;
    /* the position fields are read into locals before each call; reading
     * them inside the expression compiles differently */
    int grabX = cursor->touchX;
    int left = cursor->x;
    short x = GetTouchHistoryEntry(gTouchInput, touch)->x - (left + grabX);
    int grabY = cursor->touchY;
    int top = cursor->y;
    short y = GetTouchHistoryEntry(gTouchInput, touch)->y - (top + grabY);
    if ((gKeyInput.reading ? gKeyInput.held : 0) &
        (KEY_R | KEY_L)) {
      x = (x + 4) & ~7;
      y = (y + 4) & ~7;
    }
    int max = (dest + 2 + source) * 8, min = -(dest + 2 + source) * 8;
    ClampShort_021faa54(&x, min, max);
    ClampShort_021faa54(&y, min, max);
    cursor->originX = x;
    cursor->originY = y;
    if (dest > source) {
      menu->resizeWidgets[RESIZE_FRAME].originX = x;
      menu->resizeWidgets[RESIZE_FRAME].originY = y;
    }
    RenderResizedFramePreview(menu, dest);
    PlaySoundOnce(&menu->dragSound, SOUND_DRAG);
  }
}
