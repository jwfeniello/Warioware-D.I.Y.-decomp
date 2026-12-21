#include "wwdiy/display.h"

DisplayObject *GetDisplayChild(DisplayContainer *container, unsigned int index);
void SetControlVisibility(DisplayObject *object, int visible);

/* Sets the object that the callbacks of all of a container's children run
 * on. */
void SetChildrenReceiver(DisplayContainer *container, void *receiver)
{
    unsigned int i;

    for (i = 0; i < container->children.size; ++i) {
        GetDisplayChild(container, i)->receiver = receiver;
    }
}

/* Shows or hides all children of a container. */
void SetWidgetListVisibility(DisplayContainer *container, int visible)
{
    unsigned int i;

    for (i = 0; i < container->children.size; ++i) {
        SetControlVisibility(GetDisplayChild(container, i), visible);
    }
}
