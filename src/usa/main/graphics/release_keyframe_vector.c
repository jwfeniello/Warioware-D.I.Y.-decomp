void FreeKeyframeVectorStorage();

/* Empties a std::vector of keyframes and frees its storage. */
unsigned int *ReleaseKeyframeVector(unsigned int *vector) {
    ((int *)vector)[1] = 0;                /* size */
    FreeKeyframeVectorStorage(vector);
    return vector;
}
