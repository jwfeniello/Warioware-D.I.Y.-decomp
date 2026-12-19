/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define JumpMotionToEnd main_0200d49c_usa_m2c
#define JumpMotionToStart main_0200d480_usa_m2c
#define ClearMotion main_0200d814_usa_m2c
#define DestructKeyframeVector main_0200db3c_usa_m2c
#define DestroyVectorStorage_0200dc54 main_0200dc54_usa_m2c
#define MemClear target_020b68d0
#define OperatorDelete_02002878 target_02002878
#define SeekKeyframeToEnd target_0200d3d8
#define RewindMotion target_0200d4b4
/* NAMES END */
#include "wwdiy/widget.h"

void OperatorDelete_02002878();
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
