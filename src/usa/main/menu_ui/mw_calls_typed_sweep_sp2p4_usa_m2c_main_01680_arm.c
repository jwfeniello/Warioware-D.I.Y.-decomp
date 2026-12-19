/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScrollHelpTextWithShoulderKeys main_02038d04_usa_m2c_sweep_sp2p4_byte
#define LoadShopkeeperPicture main_020399c8_usa_m2c_sweep_sp2p4_byte
#define gKeyInput target_020c975c
#define SetRomDirectory target_0200136c
#define LoadPaletteFileToTarget target_02007f28
#define LoadCharacterDataFile target_0200897c
#define GetSpriteTileNumber target_0200aa84
#define ScrollHelpText target_02017100
#define str_Menu_Misc_020c1a88 target_020c1a88
#define str_Conductor_NCGR_P target_020c1af8
#define str_Conductor_NCLR target_020c1b0c
#define GetSpriteImagePalette target_0200ab08
#define gPalettes target_021a0a6c
/* NAMES END */
#include "wwdiy/menu_ui.h"

void SetRomDirectory();
void LoadPaletteFileToTarget();
void LoadCharacterDataFile();
int GetSpriteTileNumber();
void ScrollHelpText();
extern int str_Menu_Misc_020c1a88;        /* Menu/Misc */
extern int str_Conductor_NCGR_P;        /* Conductor.NCGR.P */
extern int str_Conductor_NCLR;        /* Conductor.NCLR */
extern unsigned char gKeyInput[];
int GetSpriteImagePalette();

/* Word 0x1C of the scene's virtual base (Task.frameTime, wwdiy/system.h);
 * the offset of the base is in the vtable, at -0xC. */
#define SCENE_FRAME_TIME(scene) \
    (*(int *)((unsigned char *)(scene) + ((int *)(scene)->vtable)[-3] + 0x1C))
#define KEY_INPUT_ENABLED 0x78     /* gKeyInput: the buttons are on */
#define PAD_L_R 0x300              /* the shoulder buttons */

/* Scrolls the help text at the bottom of the sub screen; holding L or R
 * makes it run eight times as fast. */
void ScrollHelpTextWithShoulderKeys(SceneBase *scene) {
    int keys;
    int speed;

    ScrollHelpText(scene->helpText, SCENE_FRAME_TIME(scene));
    if (gKeyInput[KEY_INPUT_ENABLED] != 0) {
        keys = *(int *)gKeyInput;
    } else {
        keys = 0;
    }
    if (keys & PAD_L_R) {
        speed = 8;
    } else {
        speed = 1;
    }
    SCENE_HELP_TEXT(scene)->speed = speed;
}

#define PICTURE_BYTES 0x2000       /* characters of one picture in the file */
#define PICTURE_COLORS 0x20        /* bytes of its 16-colour palette */

/* Loads picture `index` of Conductor.NCGR.P into a sprite's tiles and
 * palette: the person at the shop's counter (0 Abby, 4 Wario, as the first
 * demo's script TutSDemoBeit uses them; SetShopkeeper). */
void LoadShopkeeperPicture(MenuSprite *sprite, int index) {
    int tile;
    int palette;
    int target;

    SetRomDirectory(&str_Menu_Misc_020c1a88);
    target = sprite->target | GRAPHICS_OBJ;
    tile = GetSpriteTileNumber(sprite->image);
    palette = GetSpriteImagePalette(sprite->image);
    LoadCharacterDataFile(target, &str_Conductor_NCGR_P, tile << 7, index << 13, PICTURE_BYTES, 1);
    LoadPaletteFileToTarget(gPalettes, target, &str_Conductor_NCLR, palette << 5, index << 5, PICTURE_COLORS);
}
