#include "wwdiy/menu_ui.h"
#include "wwdiy/save.h"

extern SaveManagerHigh gSaveManagerHigh;
void DrawSpriteText_0203753c(MenuSprite *label, const u8 *text);

/* Writes the title of the creation being edited on a sprite. Its end is made
 * sure of first. */
void DrawWorkCreationTitle(MenuSprite *label)
{
    u8 *title = gSaveManagerHigh.writeRecord->title;

    gSaveManagerHigh.writeRecord->title[SAVE_GAME_NAME_BYTES - 1] = 0;
    DrawSpriteText_0203753c(label, title);
}
