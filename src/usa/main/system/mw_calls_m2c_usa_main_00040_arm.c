/* A reverse iterator over an update list (GetVectorReverseBegin). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IteratorNotEqual_020017cc main_020017cc_usa_m2c
/* NAMES END */
typedef struct ReverseIterator {
    void **element;
    void **base;                       /* 0x4 one past the element */
} ReverseIterator;

/* a != b for two reverse iterators. */
int IteratorNotEqual_020017cc(ReverseIterator *a, ReverseIterator *b) {
    if (a->base != b->base) {
        return 1;
    }
    return 0;
}
