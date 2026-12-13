/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChooseMakerItemIcon ov012_021e7b80_usa_m2c_consensus_control_sweep_sp2p4_default_last_6
#define SetMakerItemIcon target_021e7c18
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

extern s32 gMakerInfoItem;
extern s32 gMakerAssemblyItem;
extern s32 gMakerArtItem;
void SetMakerItemIcon(void *, s32);

/* Picks the item icon for the tab and item shown (gMakerItemIcon): the
 * background or an object on the art tab, the music icon, the assembly
 * item's or the info item's icon. */
void ChooseMakerItemIcon(MicrogameMaker *scene) {
    s16 tab;
    s32 icon;
    s32 infoIcon;

    tab = scene->tabGroup.selected;
    switch (tab) {
    case MAKER_TAB_ART:
        if (gMakerArtItem == MAKER_ART_BACKGROUND) {
            icon = MAKER_ICON_BACKGROUND;
        } else {
            icon = MAKER_ICON_OBJECT;
        }
        SetMakerItemIcon(scene, icon);
        return;
    case MAKER_TAB_MUSIC:
        SetMakerItemIcon(scene, MAKER_ICON_MUSIC);
        return;
    case MAKER_TAB_ASSEMBLY:
        SetMakerItemIcon(scene, gMakerAssemblyItem + MAKER_ICON_ASSEMBLY);
        return;
    case MAKER_TAB_INFO:
        if (gMakerInfoItem == 0) {
            infoIcon = MAKER_ICON_INFO;
        } else {
            infoIcon = MAKER_ICON_INFO + 1;
        }
        SetMakerItemIcon(scene, infoIcon);
        return;
    default:
        SetMakerItemIcon(scene, 0);
        return;
    }
}
