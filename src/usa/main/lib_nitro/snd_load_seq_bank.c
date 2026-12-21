#include "wwdiy/nitro_libs.h"

extern SndArc *NNS_SndArcGetCurrent(void);
extern void *NNS_SndArcGetFileAddress(u32 fileId);
extern void NNS_SndArcSetFileAddress(u32 fileId, void *address);
extern void *NNSi_SndArcLoadFile(u32 fileId, void *disposeCallback, void *callbackArg1, u32 callbackArg2,
                                 SndHeap *heap);
extern void SeqDisposeCallback();
extern void BankDisposeCallback();

/* The loaders below give the address of an archive file, loading it into the
 * heap if it is not in memory. With `setAddress` the archive remembers the
 * address, so that the file is found the next time. */

/* A sequence (music). */
void *LoadSeq(u32 fileId, SndHeap *heap, u8 setAddress) {
    void *address = NNS_SndArcGetFileAddress(fileId);

    if (address == NULL) {
        SndArc *archive = setAddress ? NNS_SndArcGetCurrent() : NULL;

        address = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, archive, fileId, heap);
        if (setAddress && address != NULL) {
            NNS_SndArcSetFileAddress(fileId, address);
        }
    }
    return address;
}

/* A sequence archive (sound effects). */
void *LoadSeqArc(u32 fileId, SndHeap *heap, u8 setAddress) {
    void *address = NNS_SndArcGetFileAddress(fileId);

    if (address == NULL) {
        SndArc *archive = setAddress ? NNS_SndArcGetCurrent() : NULL;

        address = NNSi_SndArcLoadFile(fileId, SeqDisposeCallback, archive, fileId, heap);
        if (setAddress && address != NULL) {
            NNS_SndArcSetFileAddress(fileId, address);
        }
    }
    return address;
}

/* A bank (instruments). */
void *LoadBank(u32 fileId, SndHeap *heap, u8 setAddress) {
    void *address = NNS_SndArcGetFileAddress(fileId);

    if (address == NULL) {
        SndArc *archive = setAddress ? NNS_SndArcGetCurrent() : NULL;

        address = NNSi_SndArcLoadFile(fileId, BankDisposeCallback, archive, fileId, heap);
        if (setAddress && address != NULL) {
            NNS_SndArcSetFileAddress(fileId, address);
        }
    }
    return address;
}
