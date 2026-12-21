typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

s32 QueueCanvasToVram();
s32 DrawRemappedSpriteText();
s32 GetKeyboardText();
s32 GetSpriteTileNumber();

/* On the assembly tab, redraws the command sprite from the text being
 * edited: copies the editor's text out (GetKeyboardText), draws
 * it into commandImage with the scene's font and sends it to the sprite's
 * tiles in sub OBJ VRAM. */
void DrawEditedCommandText(MicrogameMaker *scene) {
    struct {
        s32 text;
        u8 pad_c[24];
    } frame;

    if (scene->tabGroup.selected == MAKER_TAB_ASSEMBLY) {
        GetKeyboardText(&scene->textEditor, &frame.text);
        DrawRemappedSpriteText(&scene->commandSprite, scene->font, &frame.text, &scene->commandImage, 1, 1);
        QueueCanvasToVram(&scene->commandImage, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, GetSpriteTileNumber(scene->commandSprite.image) << 7);
    }
}
