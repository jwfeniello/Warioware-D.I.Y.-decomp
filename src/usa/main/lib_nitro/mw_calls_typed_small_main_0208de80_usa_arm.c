/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define sndheap_EraseSync main_0208de80_usa_call
#define SeqDisposeCallback main_0208e61c_usa_call
#define BankDisposeCallback main_0208e644_usa_call
#define WaveArcDisposeCallback main_0208e674_usa_call
#define WaveArcTableDisposeCallback main_0208e6a4_usa_call
#define SingleWaveDisposeCallback main_0208e6c4_usa_call
#define NNS_SndArcPlayerStartSeq main_0208e930_usa_call
#define RemoveCommandByPlayer main_0208ef5c_usa_call
#define FreeCommandBuffer main_0208efcc_usa_call
#define NothingProc main_0208f204_usa_call
#define NNSi_SndSeqArcGetSeqInfo main_0208f59c_usa_body
#define NNSi_SndFaderInit main_0208f5dc_usa
#define NNSi_SndFaderSet main_0208f5f4_usa_call
#define NNSi_SndFaderGet main_0208f61c_usa_call
#define FX_Div main_0208f6d8_usa_call
#define FX_Inv main_0208f6e8_usa_call
#define FX_DivAsync main_0208f7c0_usa_body
#define FX_Init main_0208fbc0_usa_call
#define GXS_SetGraphicsMode main_0208fe30_usa_body
#define GX_InitGXState main_0208fe74_usa_body
#define gGXState target_021d45a0
#define DisposeCallback target_0208e5c4
#define NNS_FndGetNextListObject target_0208783c
#define FX_GetDivResult target_0208f72c
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define SND_InvalidateWaveData target_020961d4
#define SND_DestroyWaveArc target_02096dc8
#define NNS_FndAppendListObject target_020876d4
#define NNS_FndRemoveListObject target_020877dc
#define NNS_SndArcGetSeqInfo target_0208d784
#define StartSeq target_0208eaa4
#define FX_InvAsync target_0208f764
#define SND_InvalidateSeqData target_02096194
#define SND_InvalidateBankData target_020961b4
#define SND_FlushCommand target_020965f4
#define SND_WaitForCommandProc target_020967b0
#define SND_GetCurrentCommandTag target_0209681c
#define SND_DestroyBank target_02096d30
#define SND_SetWaveDataAddress target_02096fe8
#define SND_GetWaveDataAddress target_0209701c
#define gSndArcStrmFreeCommands target_021d393c
/* NAMES END */
#include "wwdiy/nitro_libs.h"

/* The build links calls inside this file by address, so they need a name of
 * their own. */
#define FreeCommandBuffer_call target_0208efcc
#define NNSi_SndFaderGet_call target_0208f61c
#define FX_DivAsync_call target_0208f7c0

extern void NNS_FndAppendListObject(NNSFndList *list, void *object);
extern void NNS_FndRemoveListObject(NNSFndList *list, void *object);
extern void *NNS_FndGetNextListObject(NNSFndList *list, void *object);
extern struct SndArcSeqInfo *NNS_SndArcGetSeqInfo(int seqNo);
extern void DisposeCallback(void *address, SndArc *archive, u32 fileId);
extern BOOL StartSeq(SndHandle *handle, int playerNo, int bankNo, int priority,
                     struct SndArcSeqInfo *info, int seqNo);
extern s32 FX_GetDivResult(void);
extern void FX_InvAsync(s32 value);
extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32 state);
extern void SND_InvalidateSeqData(void *start, void *end);
extern void SND_InvalidateBankData(void *start, void *end);
extern void SND_InvalidateWaveData(void *start, void *end);
extern BOOL SND_FlushCommand(u32 flags);
extern void SND_WaitForCommandProc(u32 tag);
extern u32 SND_GetCurrentCommandTag(void);
extern void SND_DestroyBank(void *bank);
extern void SND_DestroyWaveArc(void *waveArc);
extern void SND_SetWaveDataAddress(void *waveArc, int waveNo, void *address);
extern void *SND_GetWaveDataAddress(void *waveArc, int waveNo);

/* ---- snd: heap.c and sndarc_loader.c ---- */

/* Waits until the ARM7 has worked off all commands, so that nothing it still
 * uses is overwritten. */
void sndheap_EraseSync(void) {
    u32 tag = SND_GetCurrentCommandTag();

    SND_FlushCommand(1);
    SND_WaitForCommandProc(tag);
}

/* The functions below run when a loaded file is thrown out of its sound heap:
 * the archive forgets the address, the ARM7 stops using the data, and banks
 * and wave archives are untied from each other. */

void SeqDisposeCallback(u8 *address, u32 size, SndArc *archive, u32 fileId) {
    DisposeCallback(address, archive, fileId);
    SND_InvalidateSeqData(address, address + size);
}

void BankDisposeCallback(u8 *address, u32 size, SndArc *archive, u32 fileId) {
    DisposeCallback(address, archive, fileId);
    SND_InvalidateBankData(address, address + size);
    SND_DestroyBank(address);
}

void WaveArcDisposeCallback(u8 *address, u32 size, SndArc *archive, u32 fileId) {
    DisposeCallback(address, archive, fileId);
    SND_InvalidateWaveData(address, address + size);
    SND_DestroyWaveArc(address);
}

/* Only the table of a wave archive whose waves are loaded one by one. */
void WaveArcTableDisposeCallback(u8 *address, u32 size, SndArc *archive, u32 fileId) {
    DisposeCallback(address, archive, fileId);
    SND_DestroyWaveArc(address);
}

/* One wave of such an archive. */
void SingleWaveDisposeCallback(u8 *address, u32 size, void *waveArc, int waveNo) {
    if (address == SND_GetWaveDataAddress(waveArc, waveNo)) {
        SND_SetWaveDataAddress(waveArc, waveNo, NULL);
    }
    SND_InvalidateWaveData(address, address + size);
}

/* ---- snd: sndarc_player.c ---- */

typedef struct SndArcSeqInfo {
    u32 fileId;                    /* 0x00 */
    u16 bankNo;                    /* 0x04 */
    u8 volume;                     /* 0x06 */
    u8 channelPriority;            /* 0x07 */
    u8 playerPriority;             /* 0x08 */
    u8 playerNo;                   /* 0x09 */
} SndArcSeqInfo;

/* Plays sequence `seqNo` of the sound archive with the settings it has there. */
BOOL NNS_SndArcPlayerStartSeq(SndHandle *handle, int seqNo) {
    SndArcSeqInfo *info = NNS_SndArcGetSeqInfo(seqNo);

    if (info == NULL) {
        return FALSE;
    }
    return StartSeq(handle, info->playerNo, info->bankNo, info->playerPriority, info, seqNo);
}

/* ---- snd: sndarc_stream.c ---- */

/* An order to the stream thread, e.g. to read the next part. */
typedef struct StreamCommand {
    u8 unused00[8];
    void *player;                  /* 0x08 */
} StreamCommand;

extern NNSFndList gSndArcStrmFreeCommands;

void FreeCommandBuffer_call(StreamCommand *command);

/* Drops the waiting orders of a stream player. */
void RemoveCommandByPlayer(NNSFndList *commands, void *player) {
    u32 state = OS_DisableInterrupts();
    StreamCommand *command = NNS_FndGetNextListObject(commands, NULL);
    StreamCommand *next;

    while (command != NULL) {
        next = NNS_FndGetNextListObject(commands, command);
        if (command->player == player) {
            NNS_FndRemoveListObject(commands, command);
            FreeCommandBuffer_call(command);
        }
        command = next;
    }
    OS_RestoreInterrupts(state);
}

void FreeCommandBuffer(StreamCommand *command) {
    u32 state = OS_DisableInterrupts();

    NNS_FndAppendListObject(&gSndArcStrmFreeCommands, command);
    OS_RestoreInterrupts(state);
}

/* ---- snd: output_effect.c ---- */

/* The "normal" output effect: the sound stays as it is. */
void NothingProc(void) {
}

/* ---- snd: seqdata.c ---- */

typedef struct SndSeqArcSeqInfo {
    u32 offset;                    /* 0x00 -1: there is no such sequence */
    u8 unused04[8];
} SndSeqArcSeqInfo;

typedef struct SndSeqArc {
    u8 unused00[0x1C];
    u32 count;                     /* 0x1C */
    SndSeqArcSeqInfo sequences[1]; /* 0x20 */
} SndSeqArc;

/* The record of one sound effect in a sequence archive, or NULL. */
SndSeqArcSeqInfo *NNSi_SndSeqArcGetSeqInfo(SndSeqArc *archive, int index) {
    SndSeqArcSeqInfo *info;

    if (index < 0) {
        return NULL;
    }
    if (index >= archive->count) {
        return NULL;
    }
    info = &archive->sequences[index];
    if (info->offset == -1) {
        return NULL;
    }
    return info;
}

/* ---- snd: fader.c ---- */

void NNSi_SndFaderInit(SndFader *fader) {
    fader->target = 0;
    fader->start = 0;
    fader->frames = 0;
    fader->counter = 0;
}

int NNSi_SndFaderGet_call(SndFader *fader);

/* Moves from the present value to `target` in this many frames. */
void NNSi_SndFaderSet(SndFader *fader, int target, int frames) {
    fader->start = NNSi_SndFaderGet_call(fader);
    fader->target = target;
    fader->frames = frames;
    fader->counter = 0;
}

/* The present value. */
int NNSi_SndFaderGet(SndFader *fader) {
    int frames = fader->frames;
    int counter = fader->counter;

    if (counter >= frames) {
        return fader->target;
    }
    return fader->start + counter * (fader->target - fader->start) / frames;
}

/* ---- fx and gx ---- */

void FX_DivAsync_call(u32 numerator, u32 denominator);

/* numerator / denominator in 20.12 fixed point, by the hardware divider. */
s32 FX_Div(s32 numerator, s32 denominator) {
    FX_DivAsync_call(numerator, denominator);
    return FX_GetDivResult();
}

/* 1 / value in 20.12 fixed point. */
s32 FX_Inv(s32 value) {
    FX_InvAsync(value);
    return FX_GetDivResult();
}

#define REG_DIVCNT REG16(0x04000280)
#define REG_DIV_NUMER_LOW REG32(0x04000290)
#define REG_DIV_NUMER_HIGH REG32(0x04000294)
#define REG_DIV_DENOM_LOW REG32(0x04000298)
#define REG_DIV_DENOM_HIGH REG32(0x0400029C)

/* Starts the divider with numerator << 32, 64 by 32 bits. */
void FX_DivAsync(u32 numerator, u32 denominator) {
    REG_DIVCNT = 1;
    REG_DIV_NUMER_LOW = 0;
    REG_DIV_NUMER_HIGH = numerator;
    REG_DIV_DENOM_LOW = denominator;
    REG_DIV_DENOM_HIGH = 0;
}

/* Nothing to start up in this version. */
void FX_Init(void) {
}

#define REG_DISPCNT_SUB REG32(0x04001000)

/* Background mode of the sub screen, 0 to 5. */
void GXS_SetGraphicsMode(u32 backgroundMode) {
    REG_DISPCNT_SUB = REG_DISPCNT_SUB & ~7 | backgroundMode;
}

extern GXState gGXState;

/* Takes all VRAM banks away from everything (VRAMCNT_A to I; the byte in
 * between, 0x04000247, is the shared work RAM's and stays). */
void GX_InitGXState(void) {
    gGXState.lcdc = 0;
    gGXState.bg = 0;
    gGXState.obj = 0;
    gGXState.arm7 = 0;
    gGXState.texture = 0;
    gGXState.texturePalette = 0;
    gGXState.clearImage = 0;
    gGXState.bgExtPalette = 0;
    gGXState.objExtPalette = 0;
    gGXState.subBg = 0;
    gGXState.subObj = 0;
    gGXState.subBgExtPalette = 0;
    gGXState.subObjExtPalette = 0;
    REG32(0x04000240) = 0;
    *(volatile u8 *)0x04000244 = 0;
    *(volatile u8 *)0x04000245 = 0;
    *(volatile u8 *)0x04000246 = 0;
    REG16(0x04000248) = 0;
}
