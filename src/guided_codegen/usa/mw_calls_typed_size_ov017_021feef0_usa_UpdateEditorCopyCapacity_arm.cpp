/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateFrameCopyOkButton ov017_021feef0_usa_UpdateEditorCopyCapacity
#define gGraphicsMenuObject target_021a2c64
#define SetEntryAnimation target_02011960
#define gSaveManagerHigh target_021cad24
#define gGraphicsSelectorObject target_021a2ba4
#define gGraphicsMenuAnimation target_021a2ba0
#define GetObjectArtFrameCount target_02031458
#define CountObjectAnimations target_02031408
#define CountArtBlocks target_02031200
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject;                  /* object copied from */
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* destination object and animation */
/* The frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int);
int CountObjectAnimations(u8 *, int), CountArtBlocks(u8 *, int, int);
unsigned short GetFreeObjectTileCount(u8 *);
void SetEntryAnimation(GraphicsWidget *, int, int);
}

/* Greys out the OK button (animation 2) of the frame copy grid when the
 * chosen source animation does not fit: its frame count times frameCost
 * against the free tiles, plus the destination animation's tiles when it
 * is the object's only animation (as DrawObjectEditorCapacity). */
extern "C" void UpdateFrameCopyOkButton(GraphicsObjectMenu *menu) {
  int frames;
  int space;
  u8 **owner;
  owner = &gSaveManagerHigh.game;
  frames = GetObjectArtFrameCount(*owner, gGraphicsSelectorObject, menu->animation);
  space = GetFreeObjectTileCount(*owner);
  if (CountObjectAnimations(*owner, gGraphicsMenuObject) == 1)
    space += CountArtBlocks(*owner, gGraphicsMenuObject, gGraphicsMenuAnimation);
  if (space < menu->frameCost * frames)
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 2);
  else
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 0);
}
