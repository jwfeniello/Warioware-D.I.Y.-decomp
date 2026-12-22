/* The base class IComposite (RTTI name): an object with an update list of
 * children it owns, and a Task as a virtual base (wwdiy/system.h). */
typedef struct Composite {
    void *vtable;
    void *children[3];                 /* 0x04 a PointerVector */
    void *taskVtable;                  /* 0x10 the vtable of the virtual base */
} Composite;

extern int gCompositeVtable;            /* IComposite's vtable */
extern int gCompositeTaskVtable;            /* ... for its Task */
void **DestroyVectorStorage_02001dd4(void **);
#include "wwdiy/decls/main_system.h"

/* The destructor: deletes the children and frees the
 * list. */
void *DestructComposite(Composite *object) {
    object->vtable = &gCompositeVtable;
    object->taskVtable = &gCompositeTaskVtable;
    DeleteAllChildren(object);
    DestroyVectorStorage_02001dd4(object->children);
    return object;
}

/* The deleting destructor. */
void *DeleteComposite(Composite *object) {
    object->vtable = &gCompositeVtable;
    object->taskVtable = &gCompositeTaskVtable;
    DeleteAllChildren(object);
    DestroyVectorStorage_02001dd4(object->children);
    OperatorDelete_02002878(object);
    return object;
}
