/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMicrogameDisplay main_02033220_usa_ast
#define ConstructSoundPlayer target_02005b54
#define ConstructPalette target_02007930
#define ConstructArrayElements target_020b5f70
#define DestructSoundPlayer target_02005b70
#define DestructDisplaySprite target_0203237c
#define gMicrogameDisplayVtable target_020c0ea0
#define gDisplayInterfaceVtable target_020c0efc
#define ConstructBitmapData target_02012a90
#define ConstructDisplaySprite target_020322c4
#define InitTileLayer target_0201683c
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;
typedef int s32;

extern s32 DestructSoundPlayer();
extern s32 DestructDisplaySprite();
extern u32 gMicrogameDisplayVtable;  /* the display's vtable */
extern u32 gDisplayInterfaceVtable;  /* the vtable of its base class */
extern void * ConstructSoundPlayer();
extern void * ConstructBitmapData();
extern void * ConstructDisplaySprite();
extern void ConstructPalette();
extern void InitTileLayer();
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
  display->vtable = (void **) (&gDisplayInterfaceVtable);
  display->game = 0;
  display->vtable = (void **) (&gMicrogameDisplayVtable);
  ConstructArrayElements((int) display->sprites, MICROGAME_OBJECTS, sizeof(DisplaySprite), ConstructDisplaySprite, (u32) DestructDisplaySprite);
  ConstructPalette(display->normalPalette);
  ConstructPalette(display->negativePalette);
  ConstructArrayElements((int) display->notePlayers, NOTE_PLAYERS, SOUND_HANDLE_SIZE, ConstructSoundPlayer, (u32) DestructSoundPlayer);
  ConstructSoundPlayer(display->drumPlayer);
  ConstructSoundPlayer(display->sound10C0);
  ConstructSoundPlayer(display->soundPlayer);
  ConstructSoundPlayer(display->resultPlayer);
  ConstructBitmapData(&display->background);
  InitTileLayer(display->backgroundLayer);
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
