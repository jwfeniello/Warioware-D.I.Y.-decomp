/* Routines of src/usa/main/system that other sources call.
 *
 * Declared here once for the sources that call them. Each name maps to its
 * link name through the source's NAMES block (data/link_names.tsv,
 * scripts/src_layout.py); the comment after a declaration is its address.
 * The types are plain C types: a source that sees one of these through a
 * type of its own (a struct view) keeps its own declaration. src/README.md
 * explains these headers.
 *
 * C and C++ compatible. */
#ifndef WWDIY_DECLS_MAIN_SYSTEM_H
#define WWDIY_DECLS_MAIN_SYSTEM_H
#include "wwdiy/types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Routines, by address. */
void WaitByLoop(unsigned int count); /* 0x0200066d */
void CountUtf8Characters(const char *text); /* 0x02001174 */
void *ReadFileIntoBuffer(const char *file, void *data, unsigned *length); /* 0x02001248 */
void GetDateTimeFields(int day, int *year, int *month, int *dayOfMonth, int *weekday); /* 0x0200131c */
void ConstructTask(void *handle); /* 0x0200138c */
void DeleteAllChildren(void *); /* 0x02001a88 */ /* deletes the children and empties the list */
void DestructCompositeInPlace(void *object, void *baseVtables); /* 0x02002090 */
/* Scene manager calls (main). */
void ReplaceSceneMode(void *manager, int mode); /* 0x02002288 */
void RequestSceneMode(void *manager, int mode); /* 0x02002298 */
void ReturnToPreviousScene(void *manager); /* 0x020022b0 */
void CreateSceneForMode(...); /* 0x02002620 */
void *AllocWithFlags(unsigned int size, int flags); /* 0x02002730 */
void FreeHeapLocked(void *block); /* 0x0200274c */
void *OperatorNew(unsigned int size); /* 0x02002840 */
void OperatorDelete_02002878(void *object); /* 0x02002878 */
/* DMA fill of `size` bytes at `dest` with a 32-bit value; flushes the cache
 * first when `flush` is set. */
int FlushAndDmaFill32(int queue, int dest, int value, int size, signed char flush); /* 0x02002ac0 */
int WriteCardCommand(u32 command, u32 argument); /* 0x02002c8c */
int WaitCardReady(int limit); /* 0x02003274 */
s32 CloseCardRead(void); /* 0x02003314 */
s32 OpenCardReadIfClosed(s32 address); /* 0x020033c8 */
s32 RestartCardRead(u32 address); /* 0x02003418 */
s32 CheckCardTransferArguments(s32 offset, s32 size, s32 transfer, s32 unit); /* 0x02003474 */
void ResetScreenSettings(void *a); /* 0x02003b50 */
void ApplyDisplaySettings(void *a); /* 0x02003e9c */
/* The touch position: x, y. */
unsigned short *GetTouchPosition(void *input); /* 0x020059b4 */ /* x, y */
/* Nonzero on the frame the screen is touched, probably. */
int WasTouchPressed(void *); /* 0x020059d8 */
int WasTouchReleased(...); /* 0x020059e0 */
void *ConstructSoundPlayer(void *); /* 0x02005b54 */
int DestructSoundPlayer(void *sound); /* 0x02005b70 */
void PlaySoundIfEnabled(unsigned char *player, int sound); /* 0x02005b84 */
void PlaySoundEffect(void *sound, int effect); /* 0x02005ba4 */
void StopSoundEffect(unsigned char *player, int fadeFrames); /* 0x02005bb0 */
void PlaySoundOnce(void *a, s32 b); /* 0x02005bbc */
void StopSoundPlayer(void *a, s32 b); /* 0x02005be0 */
void FreeSoundDataBuffers(void *); /* 0x02005e68 */
void PlayMusicOnce(void *a, int b); /* 0x02005f30 */
void StopMusic(unsigned char *player, s32 frames); /* 0x02005f8c */
void LoadScreenSoundGroup(void *sound, int group); /* 0x0200604c */
void SetSoundOutputMode(void *sound, int setting); /* 0x020060b8 */
void StopStreamEffect(void *player); /* 0x020061c8 */
void SetMasterVolume(u8 *sound, int volume, int remember); /* 0x0200620c */
void WriteBackupData(int *device, int offset, const void *data, unsigned int size); /* 0x020071f8 */
void StartBackupWrite(int *device, int offset, const void *data, int size); /* 0x020074dc */
void WaitForDeviceWorker(int *device); /* 0x02007580 */
s32 RetryDeviceTransfer(...); /* 0x02007600 */
int RetryCardOperation(int *device); /* 0x020076b4 */
void *DestructPalette(void *); /* 0x0200794c */
void AllocPalette(void *palette, int colors); /* 0x02007994 */
void FreePalette(...); /* 0x020079c0 */
void LoadPaletteFile(void *a, void *b, int c); /* 0x02007a58 */
// GetPaletteIndexForTarget turns VRAM target flags into a gPalettes index.
int GetPaletteIndexForTarget(int target); /* 0x02007eb0 */
void LoadPaletteFileForTarget(void *palettes, int target, void *path, int offset); /* 0x02007f08 */
void ClearVramTile(int a, int b); /* 0x020085c0 */
void CopyToVram(unsigned int target, const void *source, int offset, unsigned int size); /* 0x020086d8 */

void CallAndReturnNonZero(void *, u32, u32); /* 0x020265e0 */
int Transfer_HasDownloadFailed(void *transfer); /* 0x02026714 */
int Transfer_GetFileCount(void); /* 0x02026780 */ /* files that fit the last question */
int Transfer_QueueWorkerCommand1(int, const char *, void *, int, int *recordId); /* 0x02026814 */
int Transfer_QueueWorkerCommand2(int, const char *, int recordId, void *, int); /* 0x0202682c */
int Transfer_QueueWorkerCommand8(int, void *, int, int, int *fileId); /* 0x0202686c */

#ifdef __cplusplus
}
#endif

#endif
