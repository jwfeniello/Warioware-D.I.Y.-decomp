/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CpuLoadOAMSub_ main_02088a1c_usa_m2c
#define NNS_G2dGetUnpackedAnimBank main_02088218_usa_m2c
#define NNS_G2dBindAnimCtrl main_02088a0c_usa_m2c
#define UnPackExtendedData_ main_020883ac_usa_m2c
#define NNS_G2dGetAnimSequenceByIdx main_02088374_usa_m2c
#define NNS_FndFreeToFrmHeap main_02088110_usa_m2c
#define CpuLoadOAMMain_ main_02088a30_usa_m2c
#define NNS_G2dGetOamManagerOamCapacity main_0208911c_usa_m2c
#define NNS_G2dGetOamManagerAffineCapacity main_02089160_usa_m2c
#define MIi_CpuCopy16 target_020954f0
#define frameheap_FreeHead target_02088058
#define frameheap_FreeTail target_0208806c
#define GetUnpackedAnimBankImpl_ target_020881dc
#define NNSi_G2dUnpackUserExCellAttrBank target_0208861c
#define NNS_G2dResetAnimCtrlState target_020889ac
/* NAMES END */
#include "wwdiy/nitro_libs.h"

extern void MIi_CpuCopy16(const void *source, u32 destination, u32 size);
extern void frameheap_FreeHead(FrameHeap *heap);
extern void frameheap_FreeTail(FrameHeap *heap);
extern BOOL GetUnpackedAnimBankImpl_(void *file, void **data);
extern void NNSi_G2dUnpackUserExCellAttrBank(void *bank);
extern void NNS_G2dResetAnimCtrlState(G2dAnimCtrl *ctrl);

/* Copies into the OAM of the sub screen. */
void CpuLoadOAMSub_(const void *source, u32 offset, u32 size) {
    MIi_CpuCopy16(source, offset + 0x07000400, size);
}

/* The animation bank of an NANR file. */
BOOL NNS_G2dGetUnpackedAnimBank(void *file, void **data) {
    return GetUnpackedAnimBankImpl_(file, data);
}

/* Gives an animation control its sequence and starts it. */
void NNS_G2dBindAnimCtrl(G2dAnimCtrl *ctrl, G2dAnimSequence *sequence) {
    ctrl->sequence = sequence;
    NNS_G2dResetAnimCtrlState(ctrl);
}

/* Turns the offsets of a cell bank's user data into pointers. */
void UnPackExtendedData_(u8 *userData) {
    NNSi_G2dUnpackUserExCellAttrBank(userData + 8);
}

typedef struct G2dAnimBank {
    u16 sequenceCount;             /* 0x00 */
    u16 frameCount;                /* 0x02 */
    G2dAnimSequence *sequences;    /* 0x04 */
} G2dAnimBank;

/* The sequence with this number, or NULL. */
G2dAnimSequence *NNS_G2dGetAnimSequenceByIdx(G2dAnimBank *bank, u32 index) {
    if (bank->sequenceCount > index) {
        return &bank->sequences[index];
    }
    return NULL;
}

#define FRAME_HEAP_FREE_HEAD 1
#define FRAME_HEAP_FREE_TAIL 2

/* Frees one or both ends of a frame heap. */
void NNS_FndFreeToFrmHeap(FrameHeap *heap, int which) {
    if (which & FRAME_HEAP_FREE_HEAD) {
        frameheap_FreeHead(heap);
    }
    if (which & FRAME_HEAP_FREE_TAIL) {
        frameheap_FreeTail(heap);
    }
}

/* Copies into the OAM of the main screen. */
void CpuLoadOAMMain_(const void *source, u32 offset, u32 size) {
    MIi_CpuCopy16(source, offset + 0x07000000, size);
}

/* A range of OAM slots or affine sets: `first` to `last`, with everything
 * before `next` in use. */
typedef struct G2dOamRange {
    u16 first;                     /* 0x00 */
    u16 last;                      /* 0x02 */
    u16 next;                      /* 0x04 */
} G2dOamRange;

typedef struct G2dOamManager {
    s32 type;                      /* 0x00 */
    G2dOamRange oam;               /* 0x04 */
    G2dOamRange affine;            /* 0x0A */
} G2dOamManager;

/* Number of OAM slots the manager still has. */
u16 NNS_G2dGetOamManagerOamCapacity(G2dOamManager *manager) {
    u16 last = manager->oam.last;
    u16 next = manager->oam.next;
    BOOL valid = FALSE;

    if (next <= last + 1 && manager->oam.first <= last) {
        valid = TRUE;
    }
    if (!valid) {
        return 0;
    }
    return last - next + 1;
}

/* Number of rotation/scaling sets the manager still has. */
u16 NNS_G2dGetOamManagerAffineCapacity(G2dOamManager *manager) {
    u16 last = manager->affine.last;
    u16 next = manager->affine.next;
    BOOL valid = FALSE;

    if (next <= last + 1 && manager->affine.first <= last) {
        valid = TRUE;
    }
    if (!valid) {
        return 0;
    }
    return last - next + 1;
}
