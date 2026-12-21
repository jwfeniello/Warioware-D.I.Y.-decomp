#include "wwdiy/nitro_libs.h"

extern void NNS_FndInitList(void *list, u32 linkOffset);
extern void NNS_FndDestroyFrmHeap(void *heap);
extern void *NNS_FndCreateFrmHeapEx(u32 start, u32 size, u32 flags);
extern BOOL InitHeap(u32 heap, void *frameHeap);
extern int NNSi_SndArcLoadGroup(int groupNo, SndHeap *heap);
extern SndArc *gSndArcCurrent;

/* Makes another sound archive the current one; returns the one before. */
SndArc *NNS_SndArcSetCurrent(SndArc *archive) {
    SndArc *previous = gSndArcCurrent;

    gSndArcCurrent = archive;
    return previous;
}

/* Loads all sequences, banks and waves of a group into a sound heap. */
BOOL NNS_SndArcLoadGroup(int groupNo, SndHeap *heap) {
    if (NNSi_SndArcLoadGroup(groupNo, heap) == 0) {
        return TRUE;
    }
    return FALSE;
}

/* A sound heap section starts with the list of its blocks. */
void InitHeapSection(void *section) {
    NNS_FndInitList(section, 0);
}

#define SND_HEAP_HEADER_SIZE 0x10  /* sizeof(SndHeap) */

/* Makes a sound heap in [start, start + size). Returns it, or 0 when the
 * space is too small. */
u32 NNS_SndHeapCreate(u32 start, u32 size) {
    u32 end = start + size;
    u32 heap = (start + 3) & ~3;
    void *frameHeap;

    if (heap > end) {
        return 0;
    }
    size = end - heap;
    if (size < SND_HEAP_HEADER_SIZE) {
        return 0;
    }
    frameHeap = NNS_FndCreateFrmHeapEx(heap + SND_HEAP_HEADER_SIZE, size - SND_HEAP_HEADER_SIZE, 0);
    if (frameHeap == NULL) {
        return 0;
    }
    if (InitHeap(heap, frameHeap)) {
        return heap;
    }
    NNS_FndDestroyFrmHeap(frameHeap);
    return 0;
}
