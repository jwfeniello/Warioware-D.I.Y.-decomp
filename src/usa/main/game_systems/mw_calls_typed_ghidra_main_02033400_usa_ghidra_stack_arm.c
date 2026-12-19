/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteMicrogameDisplay main_02033400_usa_ghidra_stack
#define DestructSoundPlayer target_02005b70
#define DestructPalette target_0200794c
#define FreeHeapLocked target_0200274c
#define __cxa_vec_cleanup target_020b6020
#define DestructBitmapData target_02012b0c
#define DestructDisplaySprite target_0203237c
#define gMicrogameDisplayVtable target_020c0ea0
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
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
