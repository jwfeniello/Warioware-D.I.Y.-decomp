void DestroyVectorStorage_0200dc54();

/* Empties a std::vector of keyframes and frees its storage. */
unsigned int *InitVectorNode_0200dc38(unsigned int *vector) {
    ((int *)vector)[1] = 0;                /* size */
    DestroyVectorStorage_0200dc54(vector);
    return vector;
}
