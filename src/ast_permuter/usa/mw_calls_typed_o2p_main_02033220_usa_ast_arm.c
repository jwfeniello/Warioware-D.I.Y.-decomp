/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameDisplay main_02033220_usa_ast
#define InitSoundHandle target_02005b54
#define ConstructPaletteResource target_02007930
#define ConstructArrayElements target_020b5f70
#define DestroySoundHandle target_02005b70
#define DestructWidgetParts_0203237c target_0203237c
#define ConstructMenuWidget target_02012a90
#define ConstructDisplaySprite target_020322c4
#define InitWidgetArray target_0201683c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;

extern s32 DestroySoundHandle();
extern s32 DestructWidgetParts_0203237c();
extern u32 target_020c0ea0;  /* the display's vtable */
extern u32 target_020c0efc;  /* the vtable of its base class */
extern void * InitSoundHandle();
extern void * ConstructMenuWidget();
extern void * ConstructDisplaySprite();
extern void ConstructPaletteResource();
extern void InitWidgetArray();
/* (array, count, element size, constructor, destructor) */
extern void ConstructArrayElements();

#define SOUND_HANDLE_SIZE 8
#define NOTE_PLAYERS 4             /* one per melodic track */
#define WON_SOUND 0xbc
#define LOST_SOUND 0xbd

/* Constructs the main display (MicrogameDisplay): the base class with no
 * game, then the 15 object sprites, the two palettes, the sound handles,
 * the background canvas and its BG; the main-screen OBJ target, palette
 * rows 0, no effect running, no tile buffer yet, the result sounds 0xbc
 * and 0xbd, and the music on. */
MicrogameDisplay *ConstructMicrogameDisplay(MicrogameDisplay *display)
{
  display->vtable = (void **) (&target_020c0efc);
  display->game = 0;
  display->vtable = (void **) (&target_020c0ea0);
  ConstructArrayElements((int) display->sprites, MICROGAME_OBJECTS, sizeof(DisplaySprite), ConstructDisplaySprite, (u32) DestructWidgetParts_0203237c);
  ConstructPaletteResource(display->normalPalette);
  ConstructPaletteResource(display->negativePalette);
  ConstructArrayElements((int) display->notePlayers, NOTE_PLAYERS, SOUND_HANDLE_SIZE, InitSoundHandle, (u32) DestroySoundHandle);
  InitSoundHandle(display->drumPlayer);
  InitSoundHandle(display->sound10C0);
  InitSoundHandle(display->soundPlayer);
  InitSoundHandle(display->resultPlayer);
  ConstructMenuWidget(&display->background);
  InitWidgetArray(display->backgroundLayer);
  display->target = DISPLAY_TARGET_MAIN;
  display->bgPalette = 0;
  display->objPalette = 0;
  display->flashTime = 0;
  display->shakeTime = 0;
  display->particles = 0;
  display->frozen = 0;
  display->objectTiles = 0;
  display->extraOams = 0;
  display->wonSound = WON_SOUND;
  display->lostSound = LOST_SOUND;
  display->musicOn = 1;
  return display;
}
