#include "wwdiy/microgame_engine.h"
#include "wwdiy/decls/main_display.h"

extern int **DestructPalette();   /* destroys a palette resource */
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
