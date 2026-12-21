#include "wwdiy/nitro_libs.h"

extern SndArc *NNS_SndArcGetCurrent(void);
extern void *NNS_SndArcGetFileAddress(u32 fileId);
extern void NNS_SndArcSetFileAddress(u32 fileId, void *address);
extern void *NNSi_SndArcLoadFile(u32 fileId, void *disposeCallback, void *callbackArg1, u32 callbackArg2,
                                 SndHeap *heap);
extern void WaveArcDisposeCallback();

/* Gives the address of a wave archive (samples), loading it into the heap if
 * it is not in memory. With `setAddress` the sound archive remembers the
 * address, so that the file is found the next time. */
void *LoadWaveArc(u32 fileId, SndHeap *heap, BOOL setAddress) {
    void *address = NNS_SndArcGetFileAddress(fileId);

    if (address == NULL) {
        SndArc *archive = setAddress ? NNS_SndArcGetCurrent() : NULL;

        address = NNSi_SndArcLoadFile(fileId, WaveArcDisposeCallback, archive, fileId, heap);
        if (setAddress && address != NULL) {
            NNS_SndArcSetFileAddress(fileId, address);
        }
    }
    return address;
}
