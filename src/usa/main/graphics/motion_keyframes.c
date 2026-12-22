#include "wwdiy/widget.h"
#include "wwdiy/decls/main_system.h"

void SeekKeyframeToEnd();                  /* to the end the motion runs to */
void RewindMotion();
void MemClear();                           /* on a byte of the stack: left by inlined library helpers */

/* Jumps to the last keyframe; the motion runs forwards from now on. */
void JumpMotionToEnd(WidgetMotion *motion) {
    motion->control.reverse = 0;
    SeekKeyframeToEnd();                   /* (motion), still in its register */
}

/* Jumps to the first keyframe; the motion runs backwards from now on. */
void JumpMotionToStart(WidgetMotion *motion) {
    motion->control.reverse = 1;
    SeekKeyframeToEnd();
}

/* Rewinds a motion and removes all its keyframes. */
void ClearMotion(WidgetMotion *motion) {
    int tag;
    int count;

    RewindMotion();                        /* (motion) */
    count = motion->keyframeCount;
    MemClear(&tag, 1);
    motion->keyframeCount = motion->keyframeCount - count;
}

/* A std::vector. */
typedef struct Vector {
    void *data;
    int size;
    int capacity;
} Vector;

/* The vector's destructor: empties it and frees its storage. This one is the
 * keyframe vector's (DestructMotion). */
void *DestructKeyframeVector(Vector *vector) {
    int tag;
    int size;

    if (vector->data != 0) {
        size = vector->size;
        MemClear(&tag, 1);
        vector->size = vector->size - size;
        OperatorDelete_02002878(vector->data);
    }
    return vector;
}

/* The same code for a second element type. */
void *DestroyVectorStorage_0200dc54(Vector *vector) {
    int tag;
    int size;

    if (vector->data != 0) {
        size = vector->size;
        MemClear(&tag, 1);
        vector->size = vector->size - size;
        OperatorDelete_02002878(vector->data);
    }
    return vector;
}
