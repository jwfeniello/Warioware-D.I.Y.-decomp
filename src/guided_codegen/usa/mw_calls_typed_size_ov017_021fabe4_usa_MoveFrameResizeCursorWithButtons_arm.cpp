/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveFrameResizeCursorWithButtons ov017_021fabe4_usa_MoveFrameResizeCursorWithButtons
#define gKeyInput target_020c975c
#define GetObjectSize target_02030fec
#define ClampS16_021faa54 target_021faa54
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsSelectorObject target_021a2ba4
#define RenderResizedFramePreview target_021fde64
#define PlaySoundEffect target_02005ba4
#define PlaySoundOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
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

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern KeyInput gKeyInput;
extern int gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern int gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
u8 GetObjectSize(u8 *, int); /* object size 0-3 */
void ClampS16_021faa54(short *, short, short),
    RenderResizedFramePreview(GraphicsObjectMenu *, int),
    PlaySoundEffect(GraphicsSound *, int), PlaySoundOnce(GraphicsSound *, int),
    StopSoundHandle_02005be0(GraphicsSound *, int);
}

#define SOUND_DRAG 47
#define SOUND_DRAG_END 48
/* Keys that move the cursor: the d-pad and X, B, A, Y for up, down,
 * right, left. */
#define KEYS_MOVE (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT | KEY_A | KEY_B | KEY_X | KEY_Y)

/* Per-frame callback of the resize cursor (table entry 58), unless it is
 * held with the stylus: moves its origin with the repeating keys, 1 px a
 * step or 8 px (snapped to the grid) while L or R is held, clamped as in
 * DragFrameResizeCursor; the resize frame moves with it when the
 * destination object is the larger one. After a move it redraws the
 * preview and plays the drag sound once; when no move key is held any
 * more, it plays sound 48 if the drag sound was playing and stops it. */
extern "C" void MoveFrameResizeCursorWithButtons(GraphicsObjectMenu *menu,
                                                                    GraphicsWidget *cursor) {
  if (cursor->held)
    return;
  u8 **game = &gSaveManagerHigh.game;
  int dest = GetObjectSize(*game, gGraphicsMenuObject),
      source = GetObjectSize(*game, gGraphicsSelectorObject);
  int keys = gKeyInput.reading ? gKeyInput.repeated : 0;
  short x = cursor->originX, y = cursor->originY;
  int step =
      ((gKeyInput.reading ? gKeyInput.held : 0) & (KEY_R | KEY_L)) ? 8 : 1;
  if ((keys & KEY_UP) || (keys & KEY_X))
    y -= step;
  if ((keys & KEY_DOWN) || (keys & KEY_B))
    y += step;
  if ((keys & KEY_RIGHT) || (keys & KEY_A))
    x += step;
  if ((keys & KEY_LEFT) || (keys & KEY_Y))
    x -= step;
  if (x != cursor->originX || y != cursor->originY) {
    if (step == 8) {
      x = (x + 4) & ~7;
      y = (y + 4) & ~7;
    }
    int range = dest + 2 + source;
    int hi = range * 8, lo = -range * 8;
    ClampS16_021faa54(&x, lo, hi);
    ClampS16_021faa54(&y, lo, hi);
    cursor->originX = x;
    cursor->originY = y;
    if (dest > source) {
      menu->resizeWidgets[RESIZE_FRAME].originX = x;
      menu->resizeWidgets[RESIZE_FRAME].originY = y;
    }
    RenderResizedFramePreview(menu, dest);
    PlaySoundOnce(&menu->dragSound, SOUND_DRAG);
  } else {
    if ((gKeyInput.reading ? gKeyInput.held : 0) & KEYS_MOVE)
      return;
    if (menu->dragSound.bytes[4])
      PlaySoundEffect(&menu->soundEffects, SOUND_DRAG_END);
    StopSoundHandle_02005be0(&menu->dragSound, 0);
  }
}
