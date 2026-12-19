/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStoreGraphics ov005_021ef884_usa_LoadTransferScreenAssets
#define SetRomDirectory target_0200136c
#define LoadPaletteFile target_02007a58
#define LoadObjCharFile target_0200aff0
#define GetPaletteIndexForTarget target_02007eb0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadTransferColumnTiles target_021f0bf0
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/center.h"
#define TOUCH_BG 20                /* GRAPHICS_MAIN_ENGINE | GRAPHICS_BG */
#define TOUCH_OBJ 16               /* GRAPHICS_MAIN_ENGINE */
#define TOUCH_OBJ_PALETTE 24       /* GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ */
extern "C" {
extern char target_022082b4[];     /* "Menu/Center" */
extern char target_022082f0[], target_02208474[]; /* "CenterB1.NCLR", "CenterB2.NCLR" */
extern char target_02208310[], target_02208484[]; /* "CenterB1.NCGR.P", "CenterB2.NCGR.P" */
extern char target_022082d0[], target_02208494[]; /* "CenterO0.NCLR", "CenterO1.NCLR" */
extern char target_02208354[], target_022084a4[]; /* "CenterOB0.NCGR.P", "CenterOB1.NCGR.P" */
extern char target_022084b8[];     /* "CenterOB2.NCGR" */
void SetRomDirectory(char *), LoadPaletteFile(u8 *, char *, int),
    LoadCharacterGraphicsFile(int, char *, int, int), LoadObjCharFile(int, char *, int, int),
    LoadTransferColumnTiles(CenterScene *);
int GetPaletteIndexForTarget(int);
}

/* Switches the touch screen between the Center's graphics and the NinSoft
 * Store's (show 1): palettes always, tiles when the store is entered
 * (show and first) or left (neither), or only the shelf comes between. */
extern "C" void LoadStoreGraphics(CenterScene *scene, int show, int first) {
    u8 *palettes;
    SetRomDirectory(target_022082b4);
    int entering = 0;
    if (show && first)
        entering = 1;
    int hide = !show;
    int leaving = 0;
    if (hide) {
        if (!first)
            leaving = 1;
    }
    scene->inStore = !leaving;
    palettes = (u8 *)gPalettes;
    char *path = (!show) ? target_022082f0 : target_02208474;
    LoadPaletteFile(palettes + GetPaletteIndexForTarget(TOUCH_BG) * 12, path, 0);
    if (entering || leaving)
        LoadCharacterGraphicsFile(TOUCH_BG, leaving ? target_02208310 : target_02208484, 0, 1);
    path = (!show) ? target_022082d0 : target_02208494;
    LoadPaletteFile(palettes + GetPaletteIndexForTarget(TOUCH_OBJ_PALETTE) * 12, path, 0);
    if (entering || leaving)
        LoadObjCharFile(TOUCH_OBJ, leaving ? target_02208354 : target_022084a4, 0, 1);
    if (show)
        LoadObjCharFile(TOUCH_OBJ, target_022084b8, 0xe280, 0);
    if (show)
        LoadTransferColumnTiles(scene);
    SetRomDirectory(target_022082b4);
}
