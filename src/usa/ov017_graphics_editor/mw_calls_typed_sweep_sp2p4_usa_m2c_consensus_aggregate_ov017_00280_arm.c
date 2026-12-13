/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelectorAndRefresh ov017_021f9d1c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define SeekControlAnimationToEnd target_0200e360
#define OpenAnimationSourceSelector target_021f9a68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback gNoCallback; /* the empty callback */
u32 SeekControlAnimationToEnd(void *);
void OpenAnimationSourceSelector(GraphicsObjectMenu *);

/* Callback: clears the fade callback, opens the animation
 * source selector and finishes the animation of menuButtons[8] (cancel). */
void OpenAnimationSourceSelectorAndRefresh(GraphicsObjectMenu *menu) {
    menu->fadeCallback = gNoCallback;
    OpenAnimationSourceSelector(menu);
    SeekControlAnimationToEnd(&menu->menuButtons[8]);
}
