/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define KeyframeVectorPushBack main_0200d4f0_usa_VectorPushBack
#define MemClear target_020b68d0
#define GetKeyframeVectorCapacity target_0200db7c
#define CopyMotionKeyframe target_0200d6f4
#define Printf target_020aaedc
#define AbortProgram target_020a78d0
#define SwapVectorSizes target_02001c0c
#define InitVectorNode_0200dc38 target_0200dc38
#define OperatorNew target_02002840
#define str_vector_length_error_020c04f0 target_020c04f0
#define str_Memory_allocation_failure target_020c04d4
/* NAMES END */
#include "wwdiy/widget.h"
typedef unsigned char u8;
typedef unsigned int u32;
/* A MotionKeyframe seen as six halfwords: copying a MotionKeyframe
 * itself makes the compiler emit an operator= and call it. */
struct Elem {
    unsigned short words[sizeof(MotionKeyframe) / 2];
};

/* A motion's keyframe vector: WidgetMotion.keyframes, keyframeCount and
 * keyframeCapacity. */
struct Vec {
    Elem *data;
    u32 size;
    u32 cap;
};

/* The temporary buffer of a reallocation (an MSL split buffer): the new
 * storage with `count` elements starting at index `pos`. `marks` are bytes
 * the code passes to MemClear one at a time between steps; their purpose
 * is not known (probably exception bookkeeping). */
struct Frame {
    u8 marks[8];
    Elem *buf;
    u32 count;
    u32 cap;
    u32 *capRef;
    u32 pos;
};

extern "C" {
void MemClear(void *mark, int n);
void CopyMotionKeyframe(Elem *dst, const Elem *src);
u32 GetKeyframeVectorCapacity(Vec *vec, u32 extra);
void Printf(const char *msg);
void AbortProgram(void);
Elem *OperatorNew(u32 size);
void SwapVectorSizes(void *a, void *b);
void InitVectorNode_0200dc38(void *buffer);
/* The messages printed before aborting: too many elements, and out of
 * memory. */
extern char str_vector_length_error_020c04f0[];
extern char str_Memory_allocation_failure[];
}

/* std::vector<MotionKeyframe>::push_back: appends a copy of `value`; when
 * full, moves the keyframes into new storage of the size
 * GetKeyframeVectorCapacity picks (aborting when that is too large or the
 * allocation fails) and frees the old storage (InitVectorNode_0200dc38). */
extern "C" void KeyframeVectorPushBack(Vec *vec, const Elem *value)
{
    Frame f;
    Elem *dst;
    Elem *storage;
    u32 capacity;
    Elem *src;
    Elem *begin;
    Elem *tmp;

    MemClear(&f.marks[0], 1);
    if (vec->size < vec->cap) {
        vec->size++;
        CopyMotionKeyframe(vec->data + (vec->size - 1), value);
        return;
    }
    MemClear(&f.marks[1], 1);
    MemClear(&f.marks[6], 1);
    GetKeyframeVectorCapacity(vec, 1);
    f.buf = 0;
    f.count = 0;
    f.cap = 0;
    f.capRef = &vec->cap;
    f.pos = 0;
    capacity = GetKeyframeVectorCapacity(vec, vec->size + 1 - vec->cap);
    MemClear(&f.marks[2], 1);
    if (capacity > MOTION_MAX_KEYFRAMES) {
        Printf(str_vector_length_error_020c04f0);
        AbortProgram();
    }
    storage = OperatorNew(capacity * sizeof(Elem));
    if (storage == 0) {
        Printf(str_Memory_allocation_failure);
        AbortProgram();
    }
    f.buf = storage;
    f.cap = capacity;
    f.pos = vec->size;
    MemClear(&f.marks[3], 1);
    CopyMotionKeyframe(f.buf + f.pos + f.count, value);
    f.count++;
    begin = vec->data;
    src = begin + vec->size;
    MemClear(&f.marks[4], 1);
    dst = f.buf + f.pos;
    while (src > begin) {
        src--;
        dst--;
        if (dst != 0) /* placement new's null test */
            *dst = *src;
        f.pos--;
        f.count++;
    }
    MemClear(&f.marks[5], 1);
    vec->size = 0;
    SwapVectorSizes(&vec->cap, &f.cap);
    tmp = vec->data;
    vec->data = f.buf;
    f.buf = tmp;
    SwapVectorSizes(&vec->size, &f.count);
    InitVectorNode_0200dc38(&f.buf);
}
