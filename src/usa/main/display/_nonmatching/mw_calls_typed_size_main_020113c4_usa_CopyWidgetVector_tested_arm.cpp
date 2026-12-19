/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CopyWidgetVector main_020113c4_usa_CopyWidgetVector
#define MemClear target_020b68d0
#define AllocPointerVectorStorage target_02001e14
#define MemMove target_020a8c64
/* NAMES END */
struct Vector {
    void **data;
    unsigned size, capacity;
};

struct Allocator {
    char tag;
};

extern "C" {
Allocator *MemClear(Allocator *, unsigned);
void AllocPointerVectorStorage(Vector *, unsigned, Allocator);
void *MemMove(void *, const void *, unsigned);
}

extern "C" Vector *CopyWidgetVector(Vector *v, const Vector *volatile other) {
    v->data = 0;
    v->size = 0;
    v->capacity = 0;
    void **end = (other->data) + other->size;
    int count = ((char *)end - (char *)(other->data)) / 4;
    if (count) {
        Allocator a, b;
        AllocPointerVectorStorage(v, count, *MemClear(&a, 1));
        MemClear(&b, 1);
        MemMove(v->data + v->size, (other->data), (count) * 4);
        v->size += (count);
    }
    return v;
}