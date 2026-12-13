/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteMicrogameDisplay main_02033400_usa_ghidra_stack
#define DestroySoundHandle target_02005b70
#define DestructPaletteResource target_0200794c
#define FreeHeapLocked target_0200274c
#define DestroyArray target_020b6020
#define DestructBitmapData target_02012b0c
#define DestructWidgetParts_0203237c target_0203237c
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;

extern M2C_UNK ** DestructPaletteResource();   /* destroys a palette resource */
extern M2C_UNK ** DestructBitmapData();
extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u8 target_020c0ea0[];  /* the display's vtable */
extern void FreeHeapLocked();
extern void OperatorDelete_02002878();
/* (array, count, element size, destructor) */
extern void DestroyArray();

#define SOUND_HANDLE_SIZE 8
#define NOTE_PLAYERS 4

/* The deleting destructor of the main display (vtable slot 1): the same
 * as DestroyEditorSubResources, then frees the display itself. The tile
 * buffer is passed to FreeHeapLocked in the register it is already in;
 * the declaration has no parameters, as in the retail call. */
MicrogameDisplay * DeleteMicrogameDisplay(MicrogameDisplay *display)

{
  display->vtable = (void **)((u32)target_020c0ea0);
  if (display->objectTiles != 0) {
    FreeHeapLocked();
    display->objectTiles = 0;
  }
  DestructBitmapData(&display->background);
  DestroySoundHandle(display->resultPlayer);
  DestroySoundHandle(display->soundPlayer);
  DestroySoundHandle(display->sound10C0);
  DestroySoundHandle(display->drumPlayer);
  DestroyArray(display->notePlayers,NOTE_PLAYERS,SOUND_HANDLE_SIZE,DestroySoundHandle);
  DestructPaletteResource(display->negativePalette);
  DestructPaletteResource(display->normalPalette);
  DestroyArray(display->sprites,MICROGAME_OBJECTS,sizeof(DisplaySprite),DestructWidgetParts_0203237c);
  OperatorDelete_02002878(display);
  return display;
}
