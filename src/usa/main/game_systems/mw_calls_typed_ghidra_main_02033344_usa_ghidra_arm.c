/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructMicrogameDisplay main_02033344_usa_ghidra
#define DestroySoundHandle target_02005b70
#define DestructPaletteResource target_0200794c
#define DestroyArray target_020b6020
#define DestructBitmapData target_02012b0c
#define DestructWidgetParts_0203237c target_0203237c
#define FreeHeapLocked target_0200274c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK ** DestructPaletteResource();   /* destroys a palette resource */
extern M2C_UNK ** DestructBitmapData();
extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u32 target_020c0ea0;  /* the display's vtable */
extern void FreeHeapLocked();
/* (array, count, element size, destructor) */
extern void DestroyArray();

#define SOUND_HANDLE_SIZE 8
#define NOTE_PLAYERS 4

/* Destroys the main display (MicrogameDisplay) in the reverse order of
 * ConstructSceneRecordWidget: frees the object tile buffer, then the
 * background, the sound handles, the palettes and the object sprites.
 * ov020's destructors call it on the display at scene + 0x3F824. */
MicrogameDisplay * DestructMicrogameDisplay(MicrogameDisplay *display)

{
  display->vtable = (void **)((u32)&target_020c0ea0);
  if (display->objectTiles != 0) {
    FreeHeapLocked(display->objectTiles);
    display->objectTiles = 0;
  }
  DestructBitmapData(&display->background);
  DestroySoundHandle((int)display->resultPlayer);
  DestroySoundHandle((int)display->soundPlayer);
  DestroySoundHandle((int)display->sound10C0);
  DestroySoundHandle((int)display->drumPlayer);
  DestroyArray((int)display->notePlayers,NOTE_PLAYERS,SOUND_HANDLE_SIZE,DestroySoundHandle);
  DestructPaletteResource(display->negativePalette);
  DestructPaletteResource(display->normalPalette);
  DestroyArray((int)display->sprites,MICROGAME_OBJECTS,sizeof(DisplaySprite),DestructWidgetParts_0203237c);
  return display;
}
