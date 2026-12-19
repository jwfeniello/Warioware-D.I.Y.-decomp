/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define frameheap_FreeHead main_02088058_usa_body
#define frameheap_FreeTail main_0208806c_usa_body
#define GetUnpackedAnimBankImpl_ main_020881dc_usa_call
#define NNS_G2dGetUnpackedCellBank main_020883bc_usa_call
#define NNS_G2dGetCellDataByIdx main_020883f8_usa_body
#define NNS_G2dGetUnpackedCharacterData main_020884bc_usa_call
#define NNS_G2dUnpackNCG main_020884f8_usa
#define NNS_G2dGetUnpackedBGCharacterData main_02088508_usa_call
#define NNS_G2dUnpackBGNCG main_02088544_usa_call
#define NNS_G2dGetUnpackedPaletteData main_02088554_usa_call
#define NNS_G2dUnpackNCL main_02088590_usa
#define NNS_G2dGetUnpackedScreenData main_020885a0_usa_call
#define NNS_G2dGetAnimCtrlCurrentElement main_02088778_usa
#define NNS_G2dGetAnimCtrlCurrentFrame main_02088938_usa_body
#define NNS_G2dInitAnimCtrl main_02088954_usa_call
#define NNS_G2dInitAnimCtrlCallBackFunctor main_02088994_usa
#define NNS_G2dInitOamManagerModule main_02088a40_usa_call
#define NNS_G2dResetOamManExBuffer main_020891a4_usa_body
#define NNS_G2dGetOamManExInstance main_02089220_usa_call
#define NNS_G2dSetOamManExEntryFunctions main_02089290_usa_body
#define NNS_G2dSetImageLocation main_02089708_usa_body
#define NNSi_G2dSrtcSetTrans main_0208993c_usa_body
#define NNSi_G2dSrtcSetSRTRotZ main_02089960_usa_body
#define NNSi_G2dSrtcSetSRTScale main_02089980_usa_body
#define gG2dOamBuffers target_021cf564
#define MIi_CpuClear16 target_020954c8
#define NNS_G2dFindBinaryBlock target_020885d4
#define NNS_G2dUnpackNAN target_02088224
#define NNS_G2dUnpackNCE target_02088420
#define MIi_CpuClear32 target_02095524
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define NNS_G2dUnpackNCG_call target_020884f8
#define NNS_G2dUnpackBGNCG_call target_02088544
#define NNS_G2dUnpackNCL_call target_02088590
#define NNS_G2dInitAnimCtrlCallBackFunctor_call target_02088994
#define NNS_G2dResetOamManExBuffer_call target_020891a4

extern void *NNS_G2dFindBinaryBlock(void *file, u32 kind);
extern void NNS_G2dUnpackNAN(void *data);
extern void NNS_G2dUnpackNCE(void *data);
extern void MIi_CpuClear16(u32 value, void *destination, u32 size);
extern void MIi_CpuClear32(u32 value, void *destination, u32 size);

void NNS_G2dInitAnimCtrlCallBackFunctor_call(G2dCallBackFunctor *functor);

/* Gives back everything allocated from the start of a frame heap. */
void frameheap_FreeHead(FrameHeap *heap) {
    heap->head = heap->start;
    heap->state = NULL;
}

/* Gives back everything allocated from the end of a frame heap, in the saved
 * positions too. */
void frameheap_FreeTail(FrameHeap *heap) {
    FrameHeapState *state;

    for (state = heap->state; state != NULL; state = state->previous) {
        state->tail = heap->end;
    }
    heap->tail = heap->end;
}

/* Each NNS_G2dGetUnpacked... below finds one block of a 2D resource file,
 * turns the offsets in it into pointers and gives the data behind its header.
 * Returns FALSE when the file has no such block. */

/* NANR: the animation bank. */
BOOL GetUnpackedAnimBankImpl_(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'ABNK');

    if (block != NULL) {
        NNS_G2dUnpackNAN(block + 1);
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

/* NCER: the cell bank. */
BOOL NNS_G2dGetUnpackedCellBank(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'CEBK');

    if (block != NULL) {
        NNS_G2dUnpackNCE(block + 1);
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

#define CELL_BANK_HAS_BOUNDS 1     /* each cell carries its bounding box */

typedef struct G2dCellBank {
    u16 count;                     /* 0x00 */
    u16 attributes;                /* 0x02 CELL_BANK_* */
    u8 *cells;                     /* 0x04 */
} G2dCellBank;

/* The cell with this number, or NULL; a cell takes 16 bytes with its bounding
 * box and 8 without. */
void *NNS_G2dGetCellDataByIdx(G2dCellBank *bank, u32 index) {
    u16 attributes;
    u8 *cells;

    if (index >= bank->count) {
        return NULL;
    }
    attributes = bank->attributes;
    cells = bank->cells;
    if (attributes & CELL_BANK_HAS_BOUNDS) {
        return cells + 16 * index;
    }
    return cells + 8 * index;
}

typedef struct G2dCharacterData {
    u8 unused00[0x14];
    u32 tiles;                     /* 0x14 offset, then pointer */
} G2dCharacterData;

void NNS_G2dUnpackNCG_call(G2dCharacterData *data);
void NNS_G2dUnpackBGNCG_call(G2dCharacterData *data);

/* NCGR: the tiles of sprites. */
BOOL NNS_G2dGetUnpackedCharacterData(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'CHAR');

    if (block != NULL) {
        NNS_G2dUnpackNCG_call((G2dCharacterData *)(block + 1));
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

void NNS_G2dUnpackNCG(G2dCharacterData *data) {
    data->tiles += (u32)data;
}

/* NCGR: the tiles of a background. */
BOOL NNS_G2dGetUnpackedBGCharacterData(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'CHAR');

    if (block != NULL) {
        NNS_G2dUnpackBGNCG_call((G2dCharacterData *)(block + 1));
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

void NNS_G2dUnpackBGNCG(G2dCharacterData *data) {
    data->tiles += (u32)data;
}

typedef struct G2dPaletteData {
    u8 unused00[0x0C];
    u32 colors;                    /* 0x0C offset, then pointer */
} G2dPaletteData;

void NNS_G2dUnpackNCL_call(G2dPaletteData *data);

/* NCLR: the palette. */
BOOL NNS_G2dGetUnpackedPaletteData(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'PLTT');

    if (block != NULL) {
        NNS_G2dUnpackNCL_call((G2dPaletteData *)(block + 1));
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

void NNS_G2dUnpackNCL(G2dPaletteData *data) {
    data->colors += (u32)data;
}

/* NSCR: the tilemap; nothing in it needs unpacking. */
BOOL NNS_G2dGetUnpackedScreenData(void *file, void **data) {
    G2dBlockHeader *block = NNS_G2dFindBinaryBlock(file, 'SCRN');

    if (block != NULL) {
        *data = block + 1;
        return TRUE;
    }
    *data = NULL;
    return FALSE;
}

/* What the current frame shows: a cell or multicell record. */
void *NNS_G2dGetAnimCtrlCurrentElement(G2dAnimCtrl *ctrl) {
    return ctrl->shownFrame->content;
}

/* Number of the current frame in the sequence. The unsigned byte distance is
 * needed for the same code; a pointer difference rounds towards zero. */
u16 NNS_G2dGetAnimCtrlCurrentFrame(G2dAnimCtrl *ctrl) {
    return ((u32)ctrl->currentFrame - (u32)ctrl->sequence->frames) / sizeof(G2dAnimFrame);
}

/* Sets an animation control to its start values: playing, speed 1.0. */
void NNS_G2dInitAnimCtrl(G2dAnimCtrl *ctrl) {
    NNS_G2dInitAnimCtrlCallBackFunctor_call(&ctrl->callback);
    ctrl->currentFrame = NULL;
    ctrl->shownFrame = NULL;
    ctrl->reverse = FALSE;
    ctrl->active = TRUE;
    ctrl->currentTime = 0;
    ctrl->speed = 4096;
    ctrl->playMode = 0;
    ctrl->sequence = NULL;
}

/* No callback. */
void NNS_G2dInitAnimCtrlCallBackFunctor(G2dCallBackFunctor *functor) {
    functor->type = 0;
    functor->param = 0;
    functor->function = NULL;
    functor->frame = 0;
}

#define G2D_OAM_SLOTS 128
#define G2D_AFFINE_SETS 32
#define OAM_HIDDEN 0xC0
#define SLOT_FREE 0xFFFF

/* What each OAM (main screen, sub screen, 3D sprites) will look like, and
 * which manager holds which slot. */
typedef struct G2dOamBuffer {
    u16 oamOwners[G2D_OAM_SLOTS];  /* 0x000 */
    u16 oam[4 * G2D_OAM_SLOTS];    /* 0x100 */
    u16 affineOwners[G2D_AFFINE_SETS]; /* 0x500 */
} G2dOamBuffer;

extern G2dOamBuffer gG2dOamBuffers[3];

/* Hides all sprites and frees all slots of the three OAM copies. */
void NNS_G2dInitOamManagerModule(void) {
    MIi_CpuClear16(OAM_HIDDEN, gG2dOamBuffers[0].oam, sizeof(gG2dOamBuffers[0].oam));
    MIi_CpuClear16(OAM_HIDDEN, gG2dOamBuffers[1].oam, sizeof(gG2dOamBuffers[1].oam));
    MIi_CpuClear16(OAM_HIDDEN, gG2dOamBuffers[2].oam, sizeof(gG2dOamBuffers[2].oam));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[0].oamOwners, sizeof(gG2dOamBuffers[0].oamOwners));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[1].oamOwners, sizeof(gG2dOamBuffers[1].oamOwners));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[2].oamOwners, sizeof(gG2dOamBuffers[2].oamOwners));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[0].affineOwners, sizeof(gG2dOamBuffers[0].affineOwners));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[1].affineOwners, sizeof(gG2dOamBuffers[1].affineOwners));
    MIi_CpuClear16(SLOT_FREE, gG2dOamBuffers[2].affineOwners, sizeof(gG2dOamBuffers[2].affineOwners));
}

/* The sprites of one priority, in two lists. */
typedef struct G2dOamChunkList {
    u16 count;                     /* 0x00 */
    u16 drawn;                     /* 0x02 */
    void *chunks;                  /* 0x04 */
    void *affineChunks;            /* 0x08 */
    void *lastChunk;               /* 0x0C */
    void *lastAffineChunk;         /* 0x10 */
    void *unk14;                   /* 0x14 */
} G2dOamChunkList;

typedef struct G2dOamEntryFunctions {
    void *getOamCapacity;          /* 0x00 */
    void *getAffineCapacity;       /* 0x04 */
    void *entryNewOam;             /* 0x08 */
    void *entryNewAffine;          /* 0x0C */
} G2dOamEntryFunctions;

/* An OAM manager that sorts its sprites by priority before it enters them
 * into the real ones. */
typedef struct G2dOamManagerEx {
    G2dOamChunkList *priorities;   /* 0x00 */
    u16 chunkCount;                /* 0x04 */
    u16 usedChunks;                /* 0x06 */
    void *chunks;                  /* 0x08 */
    u16 priorityCount;             /* 0x0C */
    u16 affineCount;               /* 0x0E */
    u16 usedAffines;               /* 0x10 */
    void *affines;                 /* 0x14 */
    G2dOamEntryFunctions functions; /* 0x18 */
    u8 unused28[4];
    s32 drawOrder;                 /* 0x2C */
} G2dOamManagerEx;

void NNS_G2dResetOamManExBuffer_call(G2dOamManagerEx *manager);

/* Forgets the sprites entered since the last frame. */
void NNS_G2dResetOamManExBuffer(G2dOamManagerEx *manager) {
    u16 i;

    manager->usedChunks = 0;
    manager->usedAffines = 0;
    for (i = 0; i < manager->priorityCount; i++) {
        manager->priorities[i].count = 0;
        manager->priorities[i].affineChunks = NULL;
        manager->priorities[i].lastChunk = NULL;
        manager->priorities[i].lastAffineChunk = NULL;
        manager->priorities[i].unk14 = NULL;
    }
}

/* Sets up a sorting OAM manager on the caller's buffers. */
BOOL NNS_G2dGetOamManExInstance(G2dOamManagerEx *manager, G2dOamChunkList *priorities, int priorityCount,
                                u16 chunkCount, void *chunks, u16 affineCount, void *affines) {
    u16 count = priorityCount;

    manager->drawOrder = 0;
    MIi_CpuClear32(0, priorities, priorityCount * sizeof(G2dOamChunkList));
    manager->priorities = priorities;
    manager->priorityCount = count;
    manager->chunkCount = chunkCount;
    manager->chunks = chunks;
    manager->affineCount = affineCount;
    manager->affines = affines;
    manager->functions.getOamCapacity = NULL;
    manager->functions.getAffineCapacity = NULL;
    manager->functions.entryNewOam = NULL;
    manager->functions.entryNewAffine = NULL;
    NNS_G2dResetOamManExBuffer_call(manager);
    return TRUE;
}

/* Sets the functions that enter sprites into a real manager; a NULL keeps the
 * one that is there. */
void NNS_G2dSetOamManExEntryFunctions(G2dOamManagerEx *manager, G2dOamEntryFunctions *functions) {
    if (functions->getOamCapacity != NULL) {
        manager->functions.getOamCapacity = functions->getOamCapacity;
    }
    if (functions->getAffineCapacity != NULL) {
        manager->functions.getAffineCapacity = functions->getAffineCapacity;
    }
    if (functions->entryNewOam != NULL) {
        manager->functions.entryNewOam = functions->entryNewOam;
    }
    if (functions->entryNewAffine != NULL) {
        manager->functions.entryNewAffine = functions->entryNewAffine;
    }
}

/* Records where an image or palette is in one kind of VRAM (3D, main, sub). */
void NNS_G2dSetImageLocation(u32 *vramAddresses, int vramType, u32 address) {
    vramAddresses[vramType] = address;
}

/* Parts of a G2dSrtControl that were set. */
#define G2D_SRT_SCALE 2
#define G2D_SRT_ROTATE 4
#define G2D_SRT_TRANSLATE 8

void NNSi_G2dSrtcSetTrans(G2dSrtControl *control, s16 x, s16 y) {
    if (control->type == 1) {
        control->enabled |= G2D_SRT_TRANSLATE;
        control->x = x;
        control->y = y;
    }
}

void NNSi_G2dSrtcSetSRTRotZ(G2dSrtControl *control, u16 rotation) {
    if (control->type == 1) {
        control->enabled |= G2D_SRT_ROTATE;
        control->rotation = rotation;
    }
}

void NNSi_G2dSrtcSetSRTScale(G2dSrtControl *control, s32 scaleX, s32 scaleY) {
    if (control->type == 1) {
        control->enabled |= G2D_SRT_SCALE;
        control->scaleX = scaleX;
        control->scaleY = scaleY;
    }
}
