/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicrogameDisplay main_020334c4_usa_palette_setup
#define LoadPaletteFile target_02007a58
#define InitCanvasSurface target_01ff82f0
#define SetRomDirectory target_0200136c
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define SetTileLayer target_02016854
#define str_Menu_Misc_020c0f50 target_020c0f50
#define str_BNorm_NCLR target_020c0f5c
#define str_BNega_NCLR target_020c0f68
/* NAMES END */
#include "wwdiy/microgame_engine.h"
typedef unsigned int u32;

extern int InitCanvasSurface();
extern int SetRomDirectory();
extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int LoadPaletteFile();
extern int SetTileLayer();

extern const char str_Menu_Misc_020c0f50[]; /* Menu/Misc */

extern const char str_BNorm_NCLR[]; /* BNorm.NCLR */

extern const char str_BNega_NCLR[]; /* BNega.NCLR */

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

    SetRomDirectory(str_Menu_Misc_020c0f50);
    i = MICROGAME_OBJECTS - 1;
    do
    {
        object = i;
        display->sprites[object].id = object;
        i = object - 1;
    } while ((int)(object - 1) >= 0);
    LoadPaletteFile(display->normalPalette, str_BNorm_NCLR, 0);
    LoadPaletteFile(display->negativePalette, str_BNega_NCLR, 0);
    display->background.format = CANVAS_4BPP;
    InitCanvasSurface(&display->background, BACKGROUND_WIDTH_TILES, BACKGROUND_HEIGHT_TILES);
    SetTileLayer(display->backgroundLayer, &display->background, 23, 1);
    if (display->objectTiles)
    {
        FreeHeapLocked(display->objectTiles);
        display->objectTiles = 0;
    }
    display->objectTiles = (unsigned char *)AllocWithFlags(DISPLAY_OBJECT_TILES_SIZE, 0);
    return;
}
