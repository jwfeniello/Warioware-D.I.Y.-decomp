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
