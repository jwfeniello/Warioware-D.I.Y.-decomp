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
