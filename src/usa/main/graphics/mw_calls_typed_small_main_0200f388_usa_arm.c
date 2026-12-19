/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveDisplayObjectSidewaysThen main_0200f388_usa_call
#define ConstructDisplayContainer main_0200fe84_usa_call
#define ConstructDisplayContainerB main_0200feb4_usa_call
#define ConstructChildVector main_0200fee4_usa_call
#define GetChildVectorEnd main_0200ffe0_usa_call
#define DereferenceChildReverseIterator main_0200fff4_usa_call
#define gDisplayContainerVtable target_020c085c
#define ConstructDisplayObject target_0200dc94
#define MoveDisplayObjectByThen target_0200f2cc
/* NAMES END */
#include "wwdiy/display.h"

extern unsigned char gDisplayContainerVtable[];

void ConstructDisplayObject(DisplayObject *object);
void MoveDisplayObjectByThen(DisplayObject *object, short dx, short dy, unsigned short frames,
                             void *receiver, SceneCallback done);
/* ConstructChildVector below, by its link name (calls are resolved by address). */
void target_0200fee4(DisplayChildVector *children);

/* Moves an object sideways by `dx` pixels in `frames` frames, then calls
 * `done` on `receiver`. */
void MoveDisplayObjectSidewaysThen(DisplayObject *object, short dx, unsigned short frames, void *receiver,
                  SceneCallback done) {
    MoveDisplayObjectByThen(object, dx, 0, frames, receiver, done);
}

/* CDisplayObjectContainer's constructor, for a class built on it and (the
 * same code again) for a container of its own: no children, kept in the
 * order they are added. */
DisplayContainer *ConstructDisplayContainer(DisplayContainer *container) {
    ConstructDisplayObject(&container->object);
    container->object.methods = (const DisplayMethods *)gDisplayContainerVtable;
    target_0200fee4(&container->children);
    container->sortChildren = 0;
    return container;
}

DisplayContainer *ConstructDisplayContainerB(DisplayContainer *container) {
    ConstructDisplayObject(&container->object);
    container->object.methods = (const DisplayMethods *)gDisplayContainerVtable;
    target_0200fee4(&container->children);
    container->sortChildren = 0;
    return container;
}

/* The child vector's constructor: empty. */
void ConstructChildVector(DisplayChildVector *children) {
    children->data = 0;
    children->size = 0;
    children->capacity = 0;
}

/* The child vector's end(): the iterator after the last child. */
void GetChildVectorEnd(DisplayIterator *end, DisplayChildVector *children) {
    end->position = children->data + children->size;
}

/* The reverse iterator's operator*: where the child it stands on is kept. */
DisplayObject **DereferenceChildReverseIterator(DisplayReverseIterator *iterator) {
    iterator->deref = iterator->current - 1;
    return iterator->deref;
}
