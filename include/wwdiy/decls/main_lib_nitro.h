/* Routines of src/usa/main/lib_nitro that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_LIB_NITRO_H
#define WWDIY_DECLS_MAIN_LIB_NITRO_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
int NNS_G2dGetAnimSequenceByIdx(void *bank, unsigned short index); /* 0x02088374 */
const void *NNS_G2dGetCellDataByIdx(const void *bank, unsigned int index); /* 0x020883f8 */ /* cell `n` of a cell bank */
void NNS_G2dEntryOamManExOam(void *manager, void *oam, u32 order); /* 0x020892c4 */
void NNS_G2dTickCellAnimation(void *animation, int ticks); /* 0x02089b1c */
// palette): maps the text's characters into a BG screen.
void NNS_G2dMapScrToCharText(void *screen, int width, int height, int left, int top, int screenWidth, int firstCharacter, int palette); /* 0x0208b14c */
void NNS_SndPlayerStopSeq(void *handle, int fadeFrames); /* 0x0208c230 */ /* stops what the handle plays */
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames); /* 0x0208c240 */
void NNS_SndPlayerStopSeqAll(int fadeFrames); /* 0x0208c29c */
void NNS_SndPlayerSetVolume(void *handle, s32 volume); /* 0x0208c368 */
void NNS_SndPlayerSetTrackPitch(void *sound, int tracks, int pitch); /* 0x0208c3b0 */
void NNS_SndPlayerSetTrackPan(u8 *handle, int tracks, int pan); /* 0x0208c3d0 */
void NNS_SndPlayerSetTempoRatio(void *sound, int ratio); /* 0x0208c3f0 */
void NNSi_SndCaptureStop(void); /* 0x0208d180 */
void *NNS_SndArcGetFileAddress(u32 fileId); /* 0x0208dacc */
void NNS_SndArcSetFileAddress(u32 fileId, void *address); /* 0x0208daf4 */
void *NNS_SndHeapCreate(void *start, unsigned size); /* 0x0208db34 */
void NNS_SndHeapClear(void *heap); /* 0x0208dbbc */
int NNS_SndArcLoadGroup(int group, int heap); /* 0x0208dea0 */ /* loads a group of the sound archive into a heap */
void NNS_SndArcPlayerStartSeqArcEx(u8 *handle, int player, int bank, int priority, int seqArc, int index); /* 0x0208e9f8 */
void NNS_SndCaptureChangeOutputEffect(u32 type); /* 0x0208f074 */
/* Fixed-point division: (a << 12) / b, probably. */
int FX_Div(int a, int b); /* 0x0208f6d8 */
/* A 20.12 fixed-point operation (main 0208f764), probably the reciprocal:
 * the zoomed-out scale is computed from 7.0. */
s32 FX_Inv(s32 v); /* 0x0208f6e8 */
int FX_Sqrt(int value); /* 0x0208f6f8 */ /* 20.12 */
int FX_DivS32(int dividend, int divisor); /* 0x0208f7e8 */
int FX_ModS32(int dividend, int divisor); /* 0x0208f824 */
u16 FX_Atan2Idx(int, int); /* 0x0208fa18 */
void GX_VBlankIntr(int enabled); /* 0x0208fd10 */
void GX_DispOff(void); /* 0x0208fd44 */
void GX_DispOn(void); /* 0x0208fd80 */
void GX_SetGraphicsMode(unsigned, unsigned, unsigned); /* 0x0208fdc8 */
void GXS_SetGraphicsMode(unsigned backgroundMode); /* 0x0208fe30 */
void *G2_GetBG0ScrPtr(void); /* 0x02090f3c */
void *G2_GetBG1ScrPtr(void); /* 0x02090f90 */
void *G2_GetBG2ScrPtr(void); /* 0x02090fe4 */
void *G2S_GetBG2ScrPtr(void); /* 0x02091068 */
void *G2_GetBG3ScrPtr(void); /* 0x020910dc */
void *G2S_GetBG3ScrPtr(void); /* 0x02091160 */
u8 *G2_GetBG1CharPtr(); /* 0x02091228 */
void G2x_SetBGyAffine_(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned); /* 0x02091324 */
void OS_LockCard(u16 lockId); /* 0x02092b80 */
void OS_UnlockCard(u16 lockId); /* 0x02092b9c */
int OS_SPrintf(char *destination, const char *format, ...); /* 0x02092cbc */
int OS_SNPrintf(void *, int, char *, ...); /* 0x02092cfc */
int OS_JoinThread(void *thread); /* 0x020933e0 */
int OS_IsThreadTerminated(void *thread); /* 0x02093410 */
void OS_WakeupThreadDirect(void *thread); /* 0x020934dc */
void OS_Sleep(int milliseconds); /* 0x020936b0 */
int OS_IsRunOnEmulator(void); /* 0x02093934 */ /* always 0; probably "runs on a DSi" */
s32 OS_GetConsoleType(void); /* 0x0209393c */
void OS_InitMutex(void *mutex); /* 0x02093bcc */
void OS_LockMutex(...); /* 0x02093be4 */
void OS_UnlockMutex(...); /* 0x02093c68 */
void DC_InvalidateRange(void *start, u32 size); /* 0x02093df0 */
void DC_StoreRange(void *start, u32 size); /* 0x02093e0c */
void DC_FlushRange(void *start, unsigned int size); /* 0x02093e28 */
void OS_InitArena(void); /* 0x02093ee8 */
void OS_SetArenaLo(int arena, unsigned int start); /* 0x02094220 */
int OS_IsTickAvailable(); /* 0x020945dc */
int OS_IsAlarmAvailable(); /* 0x020947d0 */ /* probably OS_IsAlarmAvailable */
void OS_EnableInterrupts(void); /* 0x02094b58 */
u32 OS_DisableInterrupts(void); /* 0x02094b6c */
void OS_RestoreInterrupts(u32 state); /* 0x02094b80 */
u32 OS_GetCpsrIrq(void); /* 0x02094bc4 */
int OS_GetProcMode(void); /* 0x02094bd0 */
void SVC_WaitByLoop(u32 count); /* 0x02094bdc */
void OS_WaitVBlankIntr(void); /* 0x02094be8 */
void OS_GetMacAddress(u8 *address); /* 0x02094c8c */
void OS_Terminate(void); /* 0x02094ec0 */
void OS_Halt(void); /* 0x02094ed0 */
void MI_StopDma(int channel); /* 0x0209528c */
void MIi_CpuClear16(u32 value, void *destination, u32 size); /* 0x020954c8 */
void MIi_CpuCopy16(const void *source, void *target, int size); /* 0x020954f0 */
void MIi_CpuClear32(int value, void *out, int size); /* 0x02095524 */
void MIi_CpuCopy32(const void *source, void *destination, u32 size); /* 0x02095540 */
void MIi_CpuClearFast(unsigned int value, void *destination, unsigned int size); /* 0x02095568 */
void MIi_CpuCopyFast(const void *source, void *destination, unsigned int size); /* 0x020955c4 */
void MI_CpuFill8(void *destination, int value, u32 size); /* 0x0209561c */
/* (source, destination, size). */
void MI_CpuCopy8(const void *source, void *destination, unsigned int size); /* 0x020956d8 */
void MI_UncompressLZ8(const void *source, void *destination); /* 0x02095860 */
void SNDi_SetSurroundDecay(int decay); /* 0x0209628c */
void PushCommand_impl(int command, u32 value0, u32 value1, u32 value2, u32 value3); /* 0x020962ac */
void SND_WaitForCommandProc(u32 tag); /* 0x020967b0 */
u32 SND_GetCurrentCommandTag(void); /* 0x0209681c */
void PXI_Init(void); /* 0x02097058 */
void PXI_SetFifoRecvCallback(int tag, void *callback); /* 0x02097164 */
void PXIi_HandlerRecvFifoNotEmpty(void); /* 0x0209725c */
int FS_OpenFile(u8 *file, const char *path); /* 0x02098d78 */
void FS_CloseFile(u8 *file); /* 0x02098dc0 */
void FS_WaitAsync(u8 *file); /* 0x02098dfc */
void FS_LoadOverlay(int, unsigned); /* 0x020997cc */
/* The SDK's touch panel library (the last one takes the request's flag). */
void TP_Init(void); /* 0x0209a95c */
void PMi_DummyCallback(u32 result, void *arg); /* 0x0209b674 */
void PM_Init(void); /* 0x0209b6b0 */
u32 PM_SetBackLight(u32 screens, u32 on); /* 0x0209bb10 */
void PM_ForceToPowerOff(void); /* 0x0209bbe4 */
int PMi_SetAmp(int on); /* 0x0209bc38 */
void PMi_SendPxiData(u32 data); /* 0x0209bce4 */

void WMi_SetCallbackTable(int api, void (*callback)()); /* 0x0209e060 */
int WMi_SendCommand(int api, int argumentCount, ...); /* 0x0209e0d0 */
int WMi_CheckIdle(void); /* 0x0209e218 */

void MBi_CheckWmErrcode(int api, int result); /* 0x020a5190 */

void exit(int status); /* 0x020a79c8 */
int abs(int v); /* 0x020a7c48 */
int labs(int value); /* 0x020a7c54 */

#ifdef __cplusplus
}
#endif

#endif
