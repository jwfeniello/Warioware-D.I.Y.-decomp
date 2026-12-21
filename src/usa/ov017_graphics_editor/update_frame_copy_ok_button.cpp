typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject;                  /* object copied from */
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* destination object and animation */
/* The frame count of animation (object, animation). */
int GetObjectArtFrameCount(u8 *, int, int);
int CountObjectArts(u8 *, int), CountArtBlocks(u8 *, int, int);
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
  if (CountObjectArts(*owner, gGraphicsMenuObject) == 1)
    space += CountArtBlocks(*owner, gGraphicsMenuObject, gGraphicsMenuAnimation);
  if (space < menu->frameCost * frames)
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 2);
  else
    SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 0);
}
