#include "wwdiy/microgame_engine.h"

extern int **DestructPalette();   /* destroys a palette resource */
extern int **DestructBitmapData();
extern int DestructSoundPlayer();
extern int DestructDisplaySprite();
extern u8 gMicrogameDisplayVtable[];  /* the display's vtable */
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
/* (array, count, element size, destructor) */
extern void __cxa_vec_cleanup();

#define SOUND_HANDLE_SIZE 8
#define NOTE_PLAYERS 4

/* The deleting destructor of the main display (vtable slot 1): the same
 * as DestructMicrogameDisplay, then frees the display itself. The tile
 * buffer is passed to FreeHeapLocked in the register it is already in;
 * the declaration has no parameters, as in the retail call. */
MicrogameDisplay * DeleteMicrogameDisplay(MicrogameDisplay *display)

{
  display->vtable = (void **)gMicrogameDisplayVtable;
  if (display->objectTiles != 0) {
    FreeHeapLocked();
    display->objectTiles = 0;
  }
  DestructBitmapData(&display->background);
  DestructSoundPlayer(display->resultPlayer);
  DestructSoundPlayer(display->soundPlayer);
  DestructSoundPlayer(display->sound10C0);
  DestructSoundPlayer(display->drumPlayer);
  __cxa_vec_cleanup(display->notePlayers,NOTE_PLAYERS,SOUND_HANDLE_SIZE,DestructSoundPlayer);
  DestructPalette(display->negativePalette);
  DestructPalette(display->normalPalette);
  __cxa_vec_cleanup(display->sprites,MICROGAME_OBJECTS,sizeof(DisplaySprite),DestructDisplaySprite);
  OperatorDelete_02002878(display);
  return display;
}
