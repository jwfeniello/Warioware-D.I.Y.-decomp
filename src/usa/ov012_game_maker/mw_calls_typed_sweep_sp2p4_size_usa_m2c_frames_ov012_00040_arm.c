/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawEditedCommandText ov012_021e4084_usa_m2c_sweep_sp2p4_frame_24_s
#define GetKeyboardText target_0203b3d0
#define QueueCanvasToVram target_01ff87cc
#define DrawRemappedSpriteText target_02039bd8
#define GetSpriteTileNumber target_0200aa84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/microgame_maker.h"

M2C_UNK QueueCanvasToVram();
M2C_UNK DrawRemappedSpriteText();
M2C_UNK GetKeyboardText();
s32 GetSpriteTileNumber();

/* On the assembly tab, redraws the command sprite from the text being
 * edited: copies the editor's text out (GetKeyboardText), draws
 * it into commandImage with the scene's font and sends it to the sprite's
 * tiles in sub OBJ VRAM. */
void DrawEditedCommandText(MicrogameMaker *scene) {
    struct {
        M2C_UNK text;
        u8 pad_c[24];
    } frame;

    if (scene->tabGroup.selected == MAKER_TAB_ASSEMBLY) {
        GetKeyboardText(&scene->textEditor, &frame.text);
        DrawRemappedSpriteText(&scene->commandSprite, scene->font, &frame.text, &scene->commandImage, 1, 1);
        QueueCanvasToVram(&scene->commandImage, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->commandSprite.image) << 7);
    }
}
