typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void PlaySoundEffect(void *, s32);
void StopSoundPlayer(void *, s32);

/* While the button is held: stops dragSound and plays sound effect 0x30. */
void StopAndPlaySoundIfFlagged(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    if (button->held == 0) {
        return;
    }
    StopSoundPlayer(&menu->dragSound, 0);
    PlaySoundEffect(&menu->soundEffects, 0x30);
}
