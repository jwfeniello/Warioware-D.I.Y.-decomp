/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelectorAndRefresh ov017_021f9d1c_usa_m2c_consensus_sweep_sp2p4_aggregate
#define SeekControlAnimationToEnd target_0200e360
#define OpenAnimationSourceSelector target_021f9a68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#include "wwdiy/graphics_editor.h"

extern GraphicsCallback target_020bfc00; /* the empty callback */
u32 SeekControlAnimationToEnd(void *);
void OpenAnimationSourceSelector(GraphicsObjectMenu *);

/* Callback: clears the prompt control's callback, opens the animation
 * source selector and finishes the animation of widget 8 of 0x2750. */
void OpenAnimationSourceSelectorAndRefresh(GraphicsObjectMenu *menu) {
    menu->promptCallback = target_020bfc00;
    OpenAnimationSourceSelector(menu);
    SeekControlAnimationToEnd(&menu->widgets2750[8]);
}
