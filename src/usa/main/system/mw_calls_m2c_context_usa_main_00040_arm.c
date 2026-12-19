/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_02001e58 main_02001e58_usa_context
#define DestroyVectorStorage_02001ea0 target_02001ea0
/* NAMES END */
void DestroyVectorStorage_02001ea0();

/* Empties an update list (a PointerVector) and frees its storage. */
void **InitVectorNode_02001e58(void **vector) {
    ((int *)vector)[1] = 0;            /* size */
    DestroyVectorStorage_02001ea0(vector);
    return vector;
}
