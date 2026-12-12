/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopAndPlaySoundIfFlagged ov017_021fa8a0_usa_m2c_consensus_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define StopSoundHandle_02005be0 target_02005be0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);

/* While the button is held: stops sound2670 and plays sound effect 0x30. */
void StopAndPlaySoundIfFlagged(GraphicsObjectMenu *menu, GraphicsWidget *button) {
    if (button->held == 0) {
        return;
    }
    StopSoundHandle_02005be0(&menu->sound2670, 0);
    PlaySoundEffect(&menu->soundEffects, 0x30);
}
