void FreePointerVectorStorage();

/* Empties an update list (a PointerVector) and frees its storage. */
void **ReleasePointerVector(void **vector) {
    ((int *)vector)[1] = 0;            /* size */
    FreePointerVectorStorage(vector);
    return vector;
}
