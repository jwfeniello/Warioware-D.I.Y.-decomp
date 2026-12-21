#include "wwdiy/display.h"

int *CopyPointerVector();                   /* (to, from) */
void DestroyVectorStorage_02001dd4();
void ClearPointerVector();
void SwapPointerVectors();

/* CDisplayObjectContainer's REMOVE_ALL: empties the list of children and
 * frees its storage, by swapping it with a copy of the empty list. The
 * children themselves stay alive. */
void RemoveAllDisplayChildren(DisplayContainer *container) {
    DisplayChildVector empty;

    ClearPointerVector(&container->children);
    CopyPointerVector(&empty, &container->children);
    SwapPointerVectors(&empty, &container->children);
    DestroyVectorStorage_02001dd4(&empty);
}
