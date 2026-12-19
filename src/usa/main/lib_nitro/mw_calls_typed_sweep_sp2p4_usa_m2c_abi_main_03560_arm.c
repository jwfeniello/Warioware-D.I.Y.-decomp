/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadSeq main_0208e30c_usa_m2c_abi_sweep_sp2p4_natural
#define LoadSeqArc main_0208e378_usa_m2c_abi_sweep_sp2p4_natural
#define LoadBank main_0208e3e4_usa_m2c_abi_sweep_sp2p4_natural
#define NNS_SndArcGetCurrent target_0208d774
#define NNS_SndArcGetFileAddress target_0208dacc
#define NNS_SndArcSetFileAddress target_0208daf4
#define NNSi_SndArcLoadFile target_0208e26c
#define SeqDisposeCallback target_0208e61c
#define BankDisposeCallback target_0208e644
/* NAMES END */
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
