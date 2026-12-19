/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetRadioButtons main_02011d3c_usa_angr
#define __dynamic_cast target_020b6384
#define NNS_G2dRestartCellAnimation target_02089b3c
#define GetDisplayChild target_0201168c
#define SetEntryAnimation target_02011960
#define gTypeInfoCDisplayObject target_020c0544
#define typeinfo_CDisplayButton target_020c0594
/* NAMES END */
#include "wwdiy/display.h"

/* RTTI of CDisplayObject and CDisplayButton (__dynamic_cast arguments). */
#define gDisplayObjectTypeInfo gTypeInfoCDisplayObject
#define gDisplayButtonTypeInfo typeinfo_CDisplayButton

extern int NNS_G2dRestartCellAnimation(void *frameTimer);
extern DisplayButton *__dynamic_cast(void *object, void *fromType, void *toType, int flags);
extern int gDisplayObjectTypeInfo;
extern int gDisplayButtonTypeInfo;
extern DisplayObject *GetDisplayChild(DisplayRadioGroup *group, unsigned int index);
extern void SetEntryAnimation(DisplayButton *button, int state, int offset);

/* Shows every button of a radio group unselected and restarts its image
 * animation. The children are cast to CDisplayButton with
 * __dynamic_cast, which the code does not check for 0. */
void ResetRadioButtons(DisplayRadioGroup *group)
{
    unsigned int i;
    DisplayButton *button;

    for (i = 0; i < group->children.size; i += 1)
    {
        button = (DisplayButton *)GetDisplayChild(group, i);
        if (button)
            button = __dynamic_cast(button, &gDisplayObjectTypeInfo, &gDisplayButtonTypeInfo, -0x1);
        SetEntryAnimation(button, DISPLAY_BUTTON_UNSELECTED, 0);
        NNS_G2dRestartCellAnimation(button->sprite.frameTimer);
    }
    return;
}
