/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadStoreGraphics ov005_021ef884_usa_LoadTransferScreenAssets
#define str_Menu_Center target_022082b4
#define SetRomDirectory target_0200136c
#define LoadPaletteFile target_02007a58
#define LoadObjCharFile target_0200aff0
#define GetPaletteIndexForTarget target_02007eb0
#define str_CenterB1_NCLR target_022082f0
#define str_CenterB2_NCLR target_02208474
#define str_CenterB1_NCGR_P target_02208310
#define str_CenterB2_NCGR_P target_02208484
#define str_CenterO0_NCLR target_022082d0
#define str_CenterO1_NCLR target_02208494
#define str_CenterOB0_NCGR_P target_02208354
#define str_CenterOB1_NCGR_P target_022084a4
#define str_CenterOB2_NCGR target_022084b8
#define LoadCharacterGraphicsFile target_020088e0
#define UploadBigNameTiles target_021f0bf0
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/center.h"
#define TOUCH_BG 20                /* GRAPHICS_MAIN_ENGINE | GRAPHICS_BG */
#define TOUCH_OBJ 16               /* GRAPHICS_MAIN_ENGINE */
#define TOUCH_OBJ_PALETTE 24       /* GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ */
extern "C" {
extern char str_Menu_Center[];     /* "Menu/Center" */
extern char str_CenterB1_NCLR[], str_CenterB2_NCLR[]; /* "CenterB1.NCLR", "CenterB2.NCLR" */
extern char str_CenterB1_NCGR_P[], str_CenterB2_NCGR_P[]; /* "CenterB1.NCGR.P", "CenterB2.NCGR.P" */
extern char str_CenterO0_NCLR[], str_CenterO1_NCLR[]; /* "CenterO0.NCLR", "CenterO1.NCLR" */
extern char str_CenterOB0_NCGR_P[], str_CenterOB1_NCGR_P[]; /* "CenterOB0.NCGR.P", "CenterOB1.NCGR.P" */
extern char str_CenterOB2_NCGR[];     /* "CenterOB2.NCGR" */
void SetRomDirectory(char *), LoadPaletteFile(u8 *, char *, int),
    LoadCharacterGraphicsFile(int, char *, int, int), LoadObjCharFile(int, char *, int, int),
    UploadBigNameTiles(CenterScene *);
int GetPaletteIndexForTarget(int);
}

/* Switches the touch screen between the Center's graphics and the NinSoft
 * Store's (show 1): palettes always, tiles when the store is entered
 * (show and first) or left (neither), or only the shelf comes between. */
extern "C" void LoadStoreGraphics(CenterScene *scene, int show, int first) {
    u8 *palettes;
    SetRomDirectory(str_Menu_Center);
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
    char *path = (!show) ? str_CenterB1_NCLR : str_CenterB2_NCLR;
    LoadPaletteFile(palettes + GetPaletteIndexForTarget(TOUCH_BG) * 12, path, 0);
    if (entering || leaving)
        LoadCharacterGraphicsFile(TOUCH_BG, leaving ? str_CenterB1_NCGR_P : str_CenterB2_NCGR_P, 0, 1);
    path = (!show) ? str_CenterO0_NCLR : str_CenterO1_NCLR;
    LoadPaletteFile(palettes + GetPaletteIndexForTarget(TOUCH_OBJ_PALETTE) * 12, path, 0);
    if (entering || leaving)
        LoadObjCharFile(TOUCH_OBJ, leaving ? str_CenterOB0_NCGR_P : str_CenterOB1_NCGR_P, 0, 1);
    if (show)
        LoadObjCharFile(TOUCH_OBJ, str_CenterOB2_NCGR, 0xe280, 0);
    if (show)
        UploadBigNameTiles(scene);
    SetRomDirectory(str_Menu_Center);
}
