/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameDisplay main_02033344_usa_ghidra
#define DestructSoundPlayer target_02005b70
#define DestructPalette target_0200794c
#define __cxa_vec_cleanup target_020b6020
#define DestructBitmapData target_02012b0c
#define DestructDisplaySprite target_0203237c
#define gMicrogameDisplayVtable target_020c0ea0
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/microgame_engine.h"

extern int **DestructPalette();   /* destroys a palette resource */
extern int **DestructBitmapData();
extern int DestructSoundPlayer();
extern int DestructDisplaySprite();
extern int gMicrogameDisplayVtable;  /* the display's vtable */
extern void FreeHeapLocked();
/* (array, count, element size, destructor) */
extern void __cxa_vec_cleanup();

#define SOUND_HANDLE_SIZE 8
#define NOTE_PLAYERS 4

/* Destroys the main display (MicrogameDisplay) in the reverse order of
 * ConstructMicrogameDisplay: frees the object tile buffer, then the
 * background, the sound handles, the palettes and the object sprites.
 * ov020's destructors call it on the display at scene + 0x3F824. */
MicrogameDisplay * DestructMicrogameDisplay(MicrogameDisplay *display)

{
  display->vtable = (void **)&gMicrogameDisplayVtable;
  if (display->objectTiles != 0) {
    FreeHeapLocked(display->objectTiles);
    display->objectTiles = 0;
  }
  DestructBitmapData(&display->background);
  DestructSoundPlayer((int)display->resultPlayer);
  DestructSoundPlayer((int)display->soundPlayer);
  DestructSoundPlayer((int)display->sound10C0);
  DestructSoundPlayer((int)display->drumPlayer);
  __cxa_vec_cleanup((int)display->notePlayers,NOTE_PLAYERS,SOUND_HANDLE_SIZE,DestructSoundPlayer);
  DestructPalette(display->negativePalette);
  DestructPalette(display->normalPalette);
  __cxa_vec_cleanup((int)display->sprites,MICROGAME_OBJECTS,sizeof(DisplaySprite),DestructDisplaySprite);
  return display;
}
