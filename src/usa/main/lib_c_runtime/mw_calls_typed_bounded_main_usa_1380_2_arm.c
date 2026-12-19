/* An entry in the list of global objects, see __register_global_object. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define __destroy_global_chain main_020b5ed0_usa_typed_bounded
#define gGlobalObjects target_021de1c0
/* NAMES END */
typedef struct GlobalObject {
    struct GlobalObject *next;     /* 0x00 */
    void (*destructor)(void *object, int what); /* 0x04 */
    void *object;                  /* 0x08 */
} GlobalObject;

extern GlobalObject *gGlobalObjects;

/* Destroys the global objects and runs the atexit functions, the last one
 * made first. */
void __destroy_global_chain(void) {
    GlobalObject *entry;

    for (entry = gGlobalObjects; gGlobalObjects != 0; entry = gGlobalObjects) {
        gGlobalObjects = entry->next;
        entry->destructor(entry->object, -1);
    }
}
