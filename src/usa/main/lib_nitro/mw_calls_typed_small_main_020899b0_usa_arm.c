/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_G2dSrtcSetInitialValue main_020899b0_usa_call
#define NNS_G2dInitCellAnimation main_02089ac8_usa_call
#define NNS_G2dSetCellAnimationSequence main_02089b04_usa_call
#define NNS_G2dTickCellAnimation main_02089b1c_usa_call
#define NNS_G2dRestartCellAnimation main_02089b3c_usa_call
#define NNS_G2dSetCellTransferStateRequested main_02089ed8_usa_call
#define NNSi_G2dSplitCharUTF16 main_0208bdbc_usa_body
#define NNS_SndMain main_0208bf3c_usa_call
#define NNS_SndStopSoundAll main_0208bf78_usa_call
#define sndmain_BeginSleep main_0208bfcc_usa_call
#define NNS_SndHandleInit main_0208c33c_usa
#define NNSi_SndPlayerAllocHeap main_0208c7e0_usa_call
#define InsertPrioList main_0208c8cc_usa_call
#define AllocSeqPlayer main_0208c958_usa_call
#define stream_ShutdownStrm main_0208cc6c_usa_call
#define NNSi_SndCaptureInit main_0208cd74_usa
#define NNS_SndArcGetCurrent main_0208d774_usa
#define NNS_SndArcSetFileAddress main_0208daf4_usa
#define InfoDisposeCallback main_0208db10_usa
#define FatDisposeCallback main_0208db1c_usa
#define SymbolDisposeCallback main_0208db28_usa
#define NNS_SndHeapDestroy main_0208dba4_usa_call
#define NNS_SndHeapSaveState main_0208dce0_usa_call
#define NewSection main_0208de44_usa_call
#define NNS_FndGetNextListObject target_0208783c
#define SND_FlushCommand target_020965f4
#define gSndPrioSeqPlayerList target_021d2958
#define NNS_FndRemoveListObject target_020877dc
#define ApplyCurrentAnimResult_ target_020899d8
#define NNS_SndHeapClear target_0208dbbc
#define SND_StopTimer target_02095ffc
#define SND_WaitForCommandProc target_020967b0
#define SND_GetCurrentCommandTag target_0209681c
#define gSndFreeSeqPlayerList target_021d294c
#define gSndCaptureWork target_021d32f4
#define gSndArcCurrent target_021d38f0
#define NNS_FndAppendListObject target_020876d4
#define NNS_FndInsertListObject target_02087778
#define NNS_FndDestroyFrmHeap target_020880d0
#define NNS_FndAllocFromFrmHeapEx target_020880dc
#define NNS_FndRecordStateForFrmHeap target_0208813c
#define NNS_FndFreeByStateToFrmHeap target_0208818c
#define NNS_G2dTickAnimCtrl target_02088784
#define NNS_G2dInitAnimCtrl target_02088954
#define NNS_G2dResetAnimCtrlState target_020889ac
#define NNS_G2dBindAnimCtrl target_02088a0c
#define NNSi_G2dSrtcInitControl target_020899a0
#define NNSi_G2dGetCellTransferState target_02089ec0
#define NNS_SndFreeAlarm target_0208c110
#define NNS_SndPlayerStopSeqAll target_0208c29c
#define NNSi_SndPlayerMain target_0208c514
#define NNSi_SndCaptureMain target_0208cd8c
#define NNSi_SndCaptureStop target_0208d180
#define NNSi_SndCaptureBeginSleep target_0208d270
#define InitHeapSection target_0208de00
#define NNS_SndArcStrmStopAll target_0208ec64
#define NNSi_SndArcStrmMain target_0208eca8
#define player_ForceStopSeq target_0208c920
#define MIi_CpuClear16 target_020954c8
#define SNDi_SetSurroundDecay target_0209628c
#define SND_RecvCommandReply target_02096424
#define gSndPlayers target_021d2da4
#define gSndStrmList target_021d3228
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define NNS_G2dSetCellAnimationSequence_call target_02089b04
#define InsertPrioList_call target_0208c8cc
#define NewSection_call target_0208de44

extern void NNS_FndAppendListObject(NNSFndList *list, void *object);
extern void NNS_FndInsertListObject(NNSFndList *list, void *before, void *object);
extern void NNS_FndRemoveListObject(NNSFndList *list, void *object);
extern void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
extern void NNS_FndDestroyFrmHeap(void *heap);
extern void *NNS_FndAllocFromFrmHeapEx(void *heap, u32 size, int alignment);
extern BOOL NNS_FndRecordStateForFrmHeap(void *heap, u32 tag);
extern BOOL NNS_FndFreeByStateToFrmHeap(void *heap, u32 tag);
extern BOOL NNS_G2dTickAnimCtrl(G2dAnimCtrl *ctrl, s32 frames);
extern void NNS_G2dInitAnimCtrl(G2dAnimCtrl *ctrl);
extern void NNS_G2dResetAnimCtrlState(G2dAnimCtrl *ctrl);
extern void NNS_G2dBindAnimCtrl(G2dAnimCtrl *ctrl, G2dAnimSequence *sequence);
extern void NNSi_G2dSrtcInitControl(G2dSrtControl *control, s32 type);
extern struct G2dCellTransferState *NNSi_G2dGetCellTransferState(u32 handle);
extern void NNS_SndFreeAlarm(int alarm);
extern void NNS_SndPlayerStopSeqAll(int fadeFrames);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndCaptureMain(void);
extern void NNSi_SndCaptureStop(void);
extern void NNSi_SndCaptureBeginSleep(void);
extern void NNS_SndHeapClear(SndHeap *heap);
extern void InitHeapSection(void *section);
extern void NNS_SndArcStrmStopAll(int fadeFrames);
extern void NNSi_SndArcStrmMain(void);
extern void player_ForceStopSeq(SndSeqPlayer *player);
extern void MIi_CpuClear16(u32 value, void *destination, u32 size);
extern void SND_StopTimer(u32 channels, u32 captures, u32 alarms, u32 flags);
extern void SNDi_SetSurroundDecay(int decay);
extern void *SND_RecvCommandReply(u32 flags);
extern BOOL SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 tag);
extern u32 SND_GetCurrentCommandTag(void);

#define FX32_ONE 4096
#define SND_COMMAND_BLOCK 1        /* SND_FlushCommand: wait until it is sent */

/* ---- g2d: cell animations ---- */

/* Scale 1, no rotation, no offset. */
void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control) {
    MIi_CpuClear16(0, &control->scaleX, sizeof(G2dSrtControl) - 4);
    control->scaleX = FX32_ONE;
    control->scaleY = FX32_ONE;
}

/* A playing cell animation. */
typedef struct G2dCellAnimation {
    G2dAnimCtrl ctrl;              /* 0x00 */
    void *cell;                    /* 0x30 the current cell */
    void *cellBank;                /* 0x34 */
    s32 transferHandle;            /* 0x38 cell transfer state, -1 for none */
    G2dSrtControl srt;             /* 0x3C */
} G2dCellAnimation;
NITRO_FIELD(G2dCellAnimation, srt, 0x3C);

extern void ApplyCurrentAnimResult_(G2dCellAnimation *animation);
void NNS_G2dSetCellAnimationSequence_call(G2dCellAnimation *animation, G2dAnimSequence *sequence);

/* Sets up a cell animation whose tiles are all in VRAM. */
void NNS_G2dInitCellAnimation(G2dCellAnimation *animation, G2dAnimSequence *sequence, void *cellBank) {
    animation->cellBank = cellBank;
    animation->transferHandle = -1;
    NNSi_G2dSrtcInitControl(&animation->srt, 1);
    NNS_G2dInitAnimCtrl(&animation->ctrl);
    NNS_G2dSetCellAnimationSequence_call(animation, sequence);
}

/* Switches to another sequence and starts it. */
void NNS_G2dSetCellAnimationSequence(G2dCellAnimation *animation, G2dAnimSequence *sequence) {
    NNS_G2dBindAnimCtrl(&animation->ctrl, sequence);
    ApplyCurrentAnimResult_(animation);
}

/* Advances the animation; the cell is only looked up when the frame changed. */
void NNS_G2dTickCellAnimation(G2dCellAnimation *animation, s32 frames) {
    if (NNS_G2dTickAnimCtrl(&animation->ctrl, frames)) {
        ApplyCurrentAnimResult_(animation);
    }
}

/* Plays the sequence from its start again. */
void NNS_G2dRestartCellAnimation(G2dCellAnimation *animation) {
    NNS_G2dResetAnimCtrlState(&animation->ctrl);
    animation->ctrl.active = TRUE;
    ApplyCurrentAnimResult_(animation);
}

typedef struct G2dCellTransferState {
    u8 unused00[0x24];
    s32 requested;                 /* 0x24 one bit per VRAM */
    u32 sourceOffset;              /* 0x28 */
    u32 size;                      /* 0x2C */
} G2dCellTransferState;
NITRO_SIZE(G2dCellTransferState, 0x30);

/* Asks for the tiles of a cell to be copied to VRAM. */
void NNS_G2dSetCellTransferStateRequested(u32 handle, u32 sourceOffset, u32 size) {
    G2dCellTransferState *state = NNSi_G2dGetCellTransferState(handle);

    state->requested = -1;
    state->sourceOffset = sourceOffset;
    state->size = size;
}

/* Text reader: takes the next UTF-16 character. */
u16 NNSi_G2dSplitCharUTF16(const u16 **text) {
    u16 character = **text;

    *text += 1;
    return character;
}

/* ---- snd: main.c ---- */

/* Call once a frame: frees answered commands, updates the sequences, captures
 * and streams and sends this frame's commands to the ARM7. */
void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != NULL) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}

/* Stops every sound at once and waits until the ARM7 has done so. */
void NNS_SndStopSoundAll(void) {
    u32 tag;

    NNS_SndPlayerStopSeqAll(0);
    NNS_SndArcStrmStopAll(0);
    NNSi_SndCaptureStop();
    SNDi_SetSurroundDecay(0);
    SND_StopTimer(0xFFFF, 0xFFFF, 0xFFFF, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(tag);
}

/* Runs before the DS sleeps: stops the captures and waits for the ARM7. */
void sndmain_BeginSleep(void) {
    u32 tag;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    tag = SND_GetCurrentCommandTag();
    SND_FlushCommand(SND_COMMAND_BLOCK);
    SND_WaitForCommandProc(tag);
}

/* ---- snd: player.c ---- */

extern SndPlayer gSndPlayers[];
extern NNSFndList gSndFreeSeqPlayerList;
extern NNSFndList gSndPrioSeqPlayerList;

/* An empty handle. */
void NNS_SndHandleInit(SndHandle *handle) {
    handle->player = NULL;
}

/* Takes one of the heaps a player was given and ties it to a sequence. */
SndHeap *NNSi_SndPlayerAllocHeap(int playerNo, SndSeqPlayer *sequence) {
    SndPlayer *player = &gSndPlayers[playerNo];
    SndPlayerHeap *heap = NNS_FndGetNextListObject(&player->freeHeaps, NULL);

    if (heap == NULL) {
        return NULL;
    }
    NNS_FndRemoveListObject(&player->freeHeaps, heap);
    heap->player = sequence;
    sequence->heap = heap;
    NNS_SndHeapClear(heap->heap);
    return heap->heap;
}

void InsertPrioList_call(SndSeqPlayer *player);

/* Enters a sequence behind those of the same or a lower priority. */
void InsertPrioList(SndSeqPlayer *player) {
    SndSeqPlayer *next = NNS_FndGetNextListObject(&gSndPrioSeqPlayerList, NULL);

    while (next != NULL) {
        if (player->priority < next->priority) {
            break;
        }
        next = NNS_FndGetNextListObject(&gSndPrioSeqPlayerList, next);
    }
    NNS_FndInsertListObject(&gSndPrioSeqPlayerList, next, player);
}

/* Takes an ARM7 player for a new sequence. With none free the playing
 * sequence of the lowest priority has to end, unless that is above the new
 * one's: then NULL. */
SndSeqPlayer *AllocSeqPlayer(int priority) {
    SndSeqPlayer *player = NNS_FndGetNextListObject(&gSndFreeSeqPlayerList, NULL);

    if (player == NULL) {
        player = NNS_FndGetNextListObject(&gSndPrioSeqPlayerList, NULL);
        if (priority < player->priority) {
            return NULL;
        }
        player_ForceStopSeq(player);
    }
    NNS_FndRemoveListObject(&gSndFreeSeqPlayerList, player);
    player->priority = priority;
    InsertPrioList_call(player);
    return player;
}

/* ---- snd: streams and the capture ---- */

typedef struct SndStream {
    u8 unused00[0x24];
    u32 flags;                     /* 0x24 bit 0: active */
    u8 unused28[0x18];
    int alarm;                     /* 0x40 */
} SndStream;

extern NNSFndList gSndStrmList;

/* Takes a stopped stream off the list. */
void stream_ShutdownStrm(SndStream *stream) {
    NNS_SndFreeAlarm(stream->alarm);
    NNS_FndRemoveListObject(&gSndStrmList, stream);
    stream->flags &= ~1;
}

typedef struct SndCaptureWork {
    s32 initialized;               /* 0x00 */
    u8 unused04[0x44];
    s32 active;                    /* 0x48 */
} SndCaptureWork;

extern SndCaptureWork gSndCaptureWork;

void NNSi_SndCaptureInit(void) {
    gSndCaptureWork.initialized = FALSE;
    gSndCaptureWork.active = FALSE;
}

/* ---- snd: sndarc.c ---- */

extern SndArc *gSndArcCurrent;

/* The sound archive in use. */
SndArc *NNS_SndArcGetCurrent(void) {
    return gSndArcCurrent;
}

/* Records where a file of the archive was loaded, NULL when it is gone. */
void NNS_SndArcSetFileAddress(u32 fileId, void *address) {
    gSndArcCurrent->fat->files[fileId].address = address;
}

/* The three blocks of an archive forget themselves when the heap they were
 * loaded to is freed. */
void InfoDisposeCallback(void *address, u32 size, SndArc *archive) {
    archive->info = NULL;
}

void FatDisposeCallback(void *address, u32 size, SndArc *archive) {
    archive->fat = NULL;
}

void SymbolDisposeCallback(void *address, u32 size, SndArc *archive) {
    archive->symbols = NULL;
}

/* ---- snd: heap.c ---- */

/* Frees everything in a sound heap (with the dispose callbacks) and the heap. */
void NNS_SndHeapDestroy(SndHeap *heap) {
    NNS_SndHeapClear(heap);
    NNS_FndDestroyFrmHeap(heap->frameHeap);
}

BOOL NewSection_call(SndHeap *heap);

/* Saves the fill level of a sound heap. Returns its number for
 * NNS_SndHeapLoadState, -1 without memory. */
int NNS_SndHeapSaveState(SndHeap *heap) {
    if (!NNS_FndRecordStateForFrmHeap(heap->frameHeap, heap->sections.count)) {
        return -1;
    }
    if (!NewSection_call(heap)) {
        NNS_FndFreeByStateToFrmHeap(heap->frameHeap, 0);
        return -1;
    }
    return heap->sections.count - 1;
}

#define SND_HEAP_SECTION_SIZE 20

/* Starts the section that blocks allocated from now on belong to. */
BOOL NewSection(SndHeap *heap) {
    void *section = NNS_FndAllocFromFrmHeapEx(heap->frameHeap, SND_HEAP_SECTION_SIZE, 4);

    if (section == NULL) {
        return FALSE;
    }
    InitHeapSection(section);
    NNS_FndAppendListObject(&heap->sections, section);
    return TRUE;
}
