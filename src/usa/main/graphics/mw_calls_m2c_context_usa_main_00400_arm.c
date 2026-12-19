/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitVectorNode_0200dc38 main_0200dc38_usa_context
#define DestroyVectorStorage_0200dc54 target_0200dc54
/* NAMES END */
void DestroyVectorStorage_0200dc54();

/* Empties a std::vector of keyframes and frees its storage. */
unsigned int *InitVectorNode_0200dc38(unsigned int *vector) {
    ((int *)vector)[1] = 0;                /* size */
    DestroyVectorStorage_0200dc54(vector);
    return vector;
}
