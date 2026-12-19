/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReleaseSharedWeak main_020b1fa8_usa_typed
/* NAMES END */
struct SharedCount;

typedef struct SharedCountVtable {
    void (*destruct)(struct SharedCount *count);
    void (*destroy)(struct SharedCount *count);
} SharedCountVtable;

typedef struct SharedCount {
    SharedCountVtable *vtable;     /* 0x00 */
    int uses;                      /* 0x04 */
    int weakUses;                  /* 0x08 all users together count as one */
} SharedCount;

/* One weak user less; the last one frees the count itself. */
void ReleaseSharedWeak(SharedCount *count) {
    if (--count->weakUses == 0 && count) {
        count->vtable->destroy(count);
    }
}
