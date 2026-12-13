/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteAllMessageChildren main_020122f0_usa_ghidra_virtual
#define GetDisplayChild target_0201168c
#define CopyWidgetVector target_020113c4
#define ClearPointerVector target_0201139c
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define SwapPointerVectors target_0201147c
/* NAMES END */
#include "wwdiy/display.h"

extern DisplayChildVector *CopyWidgetVector(DisplayChildVector *copy, DisplayChildVector *children);
extern DisplayObject *GetDisplayChild(DisplayMessage *message, unsigned int index);
extern void **DestroyVectorStorage_02001dd4(DisplayChildVector *children);
extern void ClearPointerVector(DisplayChildVector *children);
extern void SwapPointerVectors(DisplayChildVector *a, DisplayChildVector *b);

/* CActiveMessage's REMOVE_ALL (vtable slot 18): deletes every character
 * (DELETE through its vtable), then empties the vector and gives its
 * storage back: clear (ClearPointerVector), copy into an empty temporary
 * (CopyWidgetVector), swap and free the temporary, the
 * vector(v).swap(v) idiom. */
void DeleteAllMessageChildren(DisplayMessage *message)
{
    DisplayObject *child;
    unsigned int i;
    DisplayChildVector empty;

    for (i = 0; i < message->container.children.size; i = i + 1) {
        /* The child is fetched twice, probably from a C++
         * `if (GetDisplayChild(i)) delete GetDisplayChild(i);` with delete's own
         * null test. */
        child = GetDisplayChild(message, i);
        if ((child != 0) &&
           (child = GetDisplayChild(message, i), child != 0)) {
            child->methods->destructAndDelete(child);
        }
    }
    ClearPointerVector(&message->container.children);
    CopyWidgetVector(&empty, &message->container.children);
    SwapPointerVectors(&empty, &message->container.children);
    DestroyVectorStorage_02001dd4(&empty);
    return;
}
