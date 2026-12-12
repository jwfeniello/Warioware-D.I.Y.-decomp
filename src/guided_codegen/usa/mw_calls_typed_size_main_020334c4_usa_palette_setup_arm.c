/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameDisplay main_020334c4_usa_palette_setup
#define LoadSceneResourceDefault target_02007a58
#define InitCanvasSurface target_01ff82f0
#define LoadTwoResources target_0200136c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define InitPreviewDescriptor target_02016854
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;

extern int InitCanvasSurface();
extern int LoadTwoResources();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int LoadSceneResourceDefault();
extern int InitPreviewDescriptor();

extern const char target_020c0f50[]; /* Menu/Misc */

extern const char target_020c0f5c[]; /* BNorm.NCLR */

extern const char target_020c0f68[]; /* BNega.NCLR */

#define BACKGROUND_WIDTH_TILES 24      /* 192 x 128 pixels */
#define BACKGROUND_HEIGHT_TILES 16

/* Display slot 2 of the main display: numbers the object sprites, loads
 * the normal and negative palettes from Menu/Misc, makes the background a
 * 4-bit 24 x 16-tile canvas with its BG, and allocates a new object tile
 * buffer (freeing the old one). */
void InitMicrogameDisplay(MicrogameDisplay *display)
{
    unsigned int i;
    unsigned int object;

    LoadTwoResources(target_020c0f50);
    i = MICROGAME_OBJECTS - 1;
    do
    {
        object = i;
        display->sprites[object].id = object;
        i = object - 1;
    } while ((int)(object - 1) >= 0);
    LoadSceneResourceDefault(display->normalPalette, target_020c0f5c, 0);
    LoadSceneResourceDefault(display->negativePalette, target_020c0f68, 0);
    display->background.format = CANVAS_4BPP;
    InitCanvasSurface(&display->background, BACKGROUND_WIDTH_TILES, BACKGROUND_HEIGHT_TILES);
    InitPreviewDescriptor(display->backgroundLayer, &display->background, 23, 1);
    if (display->objectTiles)
    {
        FreeHeapLocked(display->objectTiles);
        display->objectTiles = 0;
    }
    display->objectTiles = (unsigned char *)AllocWithFlags(DISPLAY_OBJECT_TILES_SIZE, 0);
    return;
}
