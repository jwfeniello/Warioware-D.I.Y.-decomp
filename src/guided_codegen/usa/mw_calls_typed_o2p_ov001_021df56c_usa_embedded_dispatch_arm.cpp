/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FreeMainMenuResources ov001_021df56c_usa_embedded_dispatch
#define ReleaseTileBuffer target_02008dec
#define gMessageBank target_021a2760
#define FreeHeapLocked target_0200274c
#define FreeResourceSlot target_0200c390
#define ReleaseImageBuffer target_01ff8364
/* NAMES END */
#include "wwdiy/main_menu.h"
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

extern u32 gMessageBank;
extern "C" void ReleaseImageBuffer(CanvasSurface *);
/* Declared without parameters and called without arguments: the compiled
 * code leaves the file block just tested in r0, which it takes. */
extern "C" void FreeHeapLocked(void);
extern "C" void ReleaseTileBuffer(MainMenuTilemap *);
extern "C" void FreeResourceSlot(s32 *, s32);

/* The scene's control (SceneBase.control): slot 9 releases the controls
 * attached to it. */
struct CallTable9 { virtual int method0(); virtual int method1(); virtual int method2(); virtual int method3(); virtual int method4(); virtual int method5(); virtual int method6(); virtual int method7(); virtual int method8(); virtual int releaseChildren(); };

/* Frees what the menu's set-up loaded: the controls attached to the scene,
 * the sign's tilemap, the five pictures and their tilemaps, the prompt
 * frame's tilemap, the sprite files and the two message banks. */
extern "C" void FreeMainMenuResources(MainMenu *menu) {
    s32 option;

    ((CallTable9 *)&menu->base.control)->releaseChildren();
    ReleaseTileBuffer(&menu->signTilemap);
    option = 0;
    do {
        ReleaseImageBuffer(&menu->pictures[option]);
        ReleaseTileBuffer(&menu->pictureTilemaps[option]);
        option += 1;
    } while (option < MAIN_MENU_OPTIONS);
    ReleaseTileBuffer(&menu->windowTilemap);
    if (menu->sprites.files[0] != 0) {
        FreeHeapLocked();
        menu->sprites.files[0] = 0;
    }
    if (menu->sprites.files[1] != 0) {
        FreeHeapLocked();
        menu->sprites.files[1] = 0;
    }
    FreeResourceSlot((s32 *) &gMessageBank, MAIN_MENU_MESSAGE_BANK);
    FreeResourceSlot((s32 *) &gMessageBank, MAIN_MENU_MESSAGE_BANK_B);
}
