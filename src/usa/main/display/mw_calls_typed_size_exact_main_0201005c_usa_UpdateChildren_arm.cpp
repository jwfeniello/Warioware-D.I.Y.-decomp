/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ProcessContainerTouch main_0201005c_usa_UpdateChildren
#define IsChildWidgetTouchable target_0200df5c
#define ChildVectorRBegin target_0200ffb8
#define GetChildrenREnd target_02010028
#define IteratorNotEqual_0200ffa0 target_0200ffa0
#define ChildReverseIteratorPostIncrement target_02010008
#define DereferenceChildReverseIterator target_0200fff4
#define GetChildVectorEnd target_0200ffe0
#define QuickSort target_0201034c
#define ComparePriorityGreater target_02010044
/* NAMES END */
#include "wwdiy/display.h"

/* The iterators in the order the retail frame has them. */
struct TouchPassFrame {
    DisplayIterator last;               /* 0x18 */
    DisplayIterator first;              /* 0x1c */
    DisplayReverseIterator end1;        /* 0x20 */
    DisplayReverseIterator previous1;   /* 0x28 */
    DisplayReverseIterator it2;         /* 0x30 */
    DisplayReverseIterator it1;         /* 0x38 */
};

extern "C" {
int IsChildWidgetTouchable(DisplayContainer *container, int handled, int blocked);
void ChildVectorRBegin(DisplayReverseIterator *it, DisplayChildVector *children);
void GetChildrenREnd(DisplayReverseIterator *it, DisplayChildVector *children);
int IteratorNotEqual_0200ffa0(DisplayReverseIterator *a, DisplayReverseIterator *b);
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *it);
void ChildReverseIteratorPostIncrement(DisplayReverseIterator *previous, DisplayReverseIterator *it, int postfix);
void GetChildVectorEnd(DisplayIterator *end, DisplayChildVector *children);
void QuickSort(DisplayIterator first, DisplayIterator last, void *compare);
int ComparePriorityGreater(DisplayObject *a, DisplayObject *b);
}

/* A press callback as stored in the object; only compared with 0 here. */
class DisplayReceiver;
typedef void (DisplayReceiver::*DisplayHandler)();
#define PRESS_HANDLER(object) (*(DisplayHandler *)&(object)->press)

#define TOUCHED(object) (DISPLAY_VIRTUAL(object)->Touched())
#define CURRENT(it) (*DereferenceChildReverseIterator(it))

/* CDisplayObjectContainer's touch pass (vtable slot 5). `handled` says an
 * object in front already took the touch, `blocked` that a touched parent
 * with a press callback covers this one; the result is the new `handled`.
 * The container first takes the touch itself (IsChildWidgetTouchable),
 * marks every child touchPending, sorts the children when sortChildren is
 * set, then passes the touch to its enabled, visible children from the
 * last (lowest order) to the first, stopping when it is locked. A child
 * with blocksTouch counts as handled. */
extern "C" int ProcessContainerTouch(DisplayContainer *container, int handled, int blocked)
{
    TouchPassFrame frame;
    DisplayHandler press;
    DisplayReverseIterator previous2;
    DisplayReverseIterator end2;
    int blocks;
    DisplayObject *child;

    if (!container->object.flags.enabled)
        return handled;
    handled = (handled | IsChildWidgetTouchable(container, handled, blocked)) != 0;
    blocked = (blocked | (TOUCHED(&container->object) && !container->object.flags.locked &&
                          PRESS_HANDLER(&container->object) && !container->object.flags.passTouch)) != 0;

    ChildVectorRBegin(&frame.it1, &container->children);
    while (GetChildrenREnd(&frame.end1, &container->children),
           IteratorNotEqual_0200ffa0(&frame.it1, &frame.end1)) {
        child = CURRENT(&frame.it1);
        child->flags21.touchPending = 1;
        ChildReverseIteratorPostIncrement(&frame.previous1, &frame.it1, 0);
    }

    if (!container->object.flags.visible || !container->object.motionFlags.shown)
        return handled;

    if (container->sortChildren != 0) {
        frame.first.position = container->children.data;
        GetChildVectorEnd(&frame.last, &container->children);
        QuickSort(frame.first, frame.last, (void *)ComparePriorityGreater);
    }

    ChildVectorRBegin(&frame.it2, &container->children);
    while (GetChildrenREnd(&end2, &container->children),
           IteratorNotEqual_0200ffa0(&frame.it2, &end2)) {
        if (container->object.flags.locked || container->object.motionFlags.locked)
            break;
        if (CURRENT(&frame.it2)->flags.visible && CURRENT(&frame.it2)->motionFlags.shown) {
            int covers;
            int alwaysHandled = CURRENT(&frame.it2)->flags21.blocksTouch != 0;
            child = CURRENT(&frame.it2);
            int used = DISPLAY_VIRTUAL(child)->Touch(handled, blocked);
            handled = (handled | (used | alwaysHandled)) != 0;
            blocks = 0;
            covers = 0;
            child = CURRENT(&frame.it2);
            if (TOUCHED(child) != 0 && !CURRENT(&frame.it2)->flags.locked)
                covers = 1;
            if (covers) {
                covers = 0;
                press = PRESS_HANDLER(CURRENT(&frame.it2));
                /* The container's passTouch, not the child's. */
                if (press != 0 && !container->object.flags.passTouch)
                    covers = 1;
                if (covers)
                    blocks = 1;
            }
            blocked = (blocked | blocks) != 0;
        }
        ChildReverseIteratorPostIncrement(&previous2, &frame.it2, 0);
    }
    return handled;
}
