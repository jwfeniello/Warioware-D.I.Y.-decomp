/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRadioButton main_02011cc8_usa_m2c_abi_sweep_sp2p4_byte
#define ResetRadioButtons target_02011d3c
#define NNS_G2dRestartCellAnimation target_02089b3c
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayButton target_020c0594
#define SetEntryAnimation target_02011960
#define GetDisplayChild target_0201168c
#define __dynamic_cast target_020b6384
/* NAMES END */
#include "wwdiy/display.h"

void ResetRadioButtons();
void NNS_G2dRestartCellAnimation();                 /* starts a NitroSystem animation over */
extern int gTypeInfoCDisplayObject;                /* typeinfo of CDisplayObject */
extern int typeinfo_CDisplayButton;                /* typeinfo of CDisplayButton */
int SetEntryAnimation();
void *GetDisplayChild();
void *__dynamic_cast();

/* Selects button `index` of a radio group, or none when it is negative: all
 * buttons get the picture of an unselected one, and this one the selected
 * picture, from its first frame. */
void SelectRadioButton(DisplayRadioGroup *group, short index) {
    void *child;
    DisplayButton *button;

    ResetRadioButtons();                   /* (group), still in its register */
    group->previous = group->selected;
    group->selected = index;
    if (group->selected < 0) {
        return;
    }
    child = GetDisplayChild(group, (unsigned int)index);
    button = child;
    if (button != 0) {
        button = __dynamic_cast(child, &gTypeInfoCDisplayObject, &typeinfo_CDisplayButton, -1);
    }
    SetEntryAnimation(button, DISPLAY_BUTTON_SELECTED, 0);
    NNS_G2dRestartCellAnimation(button->sprite.frameTimer);
}
