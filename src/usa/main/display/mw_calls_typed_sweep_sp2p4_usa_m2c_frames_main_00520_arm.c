/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RemoveAllDisplayChildren main_02011360_usa_m2c_sweep_sp2p4_frame_c
#define CopyPointerVector target_020113c4
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define ClearPointerVector target_0201139c
#define SwapPointerVectors target_0201147c
/* NAMES END */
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
