/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPromptLayout main_02038880_usa_coord_state
/* NAMES END */
#include "wwdiy/menu_ui.h"

/* Sets the whole layout of the prompt window: the window and text areas in
 * tiles, the frame tilemap, the message, the text's first BG1 character
 * and top line, unknown198, the text background colour and the opening
 * and closing sounds. */
void SetPromptLayout(SceneBase *scene,
    short x, short y, short width, unsigned short height,
    short textX, short textY, unsigned short textWidth, unsigned short textHeight,
    void *tiles, int message, unsigned short textFirstTile, int textTop,
    unsigned char unknown198, int textBackground, short openSound, short closeSound) {
    scene->promptX = x;
    scene->promptY = y;
    scene->promptWidth = width;
    scene->promptHeight = height;
    scene->textX = textX;
    scene->textY = textY;
    scene->textWidth = textWidth;
    scene->textHeight = textHeight;
    scene->promptTiles = tiles;
    scene->promptMessage = message;
    scene->textFirstTile = textFirstTile;
    scene->textTop = textTop;
    scene->unknown198 = unknown198;
    scene->textBackground = textBackground;
    scene->openSound = openSound;
    scene->closeSound = closeSound;
}
