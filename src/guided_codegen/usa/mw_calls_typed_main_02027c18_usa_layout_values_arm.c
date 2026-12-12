/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitGameStartup main_02027c18_usa_layout_values
#define InitLidCallbacks target_02026910
#define InitGameSystems target_02027f3c
#define WaitRtcCommand_c5c0 target_0209c634
#define SeedMicrogameRandomState target_01ff813c
#define InitCartridgeDevice target_02006cb0
#define NextMicrogameRandomValue target_01ff8024
#define WriteCartridgeBackupData target_02006f38
#define IsLidOrWorkerIdle target_02007558
#define RetryCardOperation target_020076b4
#define InitLidState target_0202695c
#define EnterLidSleep target_02026ae0
#define HandleLidStateChange target_02026b84
#define HandleOpenLid target_02026c6c
#define WakeSubScreenFromLidClose target_02026d78
#define ConstructStreamBase target_02027398
#define AttachSceneResource target_02027ff8
#define InitializeSceneRuntime target_02028050
#define ResetSceneRuntimeTimers target_020280f4
#define ResetSceneRuntimeGlobalsA target_02028114
#define GetSaveBlockOffset target_020285b4
#define IsUnlockRowComplete target_02029620
#define AddCollectedItem target_0202a6d0
#define SetGroupAndFindUnused target_0202c4b0
#define GetSaveRecordSize target_0202d410
#define IsValidArchiveHeader target_0202da58
#define IsObjectSlotUsed target_02030964
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectFrameTiles_020314c0 target_020314c0
#define OS_CreateThread target_02093140
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define FS_OpenFile target_02098d78
#define FileResetSeekState target_02098dc0
#define FS_WaitAsync target_02098dfc
#define FS_SeekFile target_02098f24
#define FS_LoadOverlay target_020997cc
#define FS_UnloadOverlay target_02099820
#define FsSyncCall_ba88 target_0209bb10
#define PM_GetBackLight target_0209bc84
#define PM_SetLCDPower target_0209c234
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define IsModeNot3 target_021e09b8
#define IsModeNot2 target_021e09d4
#define ReleaseTransferSceneResources target_021e0aa8
#define UnloadTransferOverlay target_021e0b80
#define GetMicrogameObjectSlotOrder target_02031618
#define GetTiledPixel4bpp target_0202ccb8
#define GetObjectAnimationByte target_02030fec
#define GetLatestDate target_0202d3c4
#define GetSaveGroupEntryValue target_0202a350
#define GetSaveGroupEntry target_0202a448
#define GetRecordStatPrimary target_0202a5a0
#define GetCurrentDayNumber target_0202d37c
#define FillBufferRange target_01ff8398
#define SetCanvasPixel target_01ff89bc
#define ConstructResourceHandle target_0200138c
#define FreeHeapLocked target_0200274c
#define DestructSceneBase target_02003b50
#define InitChannelTable target_02004df4
#define InitDeviceState target_02005024
#define DoNothing_0200506c target_0200506c
#define InitSoundStreamHeapAndThread target_02005cb4
#define ShutdownSoundSystem_02005d5c target_02005d5c
#define ForwardLidCall_02006238 target_02006238
#define StartCardWriteThread target_02007188
#define StartCardLoadThread target_020074dc
#define WaitForDeviceWorkerThunk target_0200754c
#define WaitForDeviceWorker target_02007580
#define CallIfEnabled target_020075e0
#define LoadSystemResourceFiles target_0200781c
#define FreeResourceHandle target_02007894
#define InitPaletteBuffers target_02007de0
#define FreeDynamicBufferArray7 target_02007e24
#define DoNothing_02008150 target_02008150
#define ResetBackgroundLayers target_02009b20
#define DestroyControlArray8 target_02009b64
#define InitResourceBufferPool target_0200ac60
#define ReloadMessageBank target_0200c29c
#define FreeAllResourceSlots target_0200c2b8
#define ResetSceneRuntimeGlobals target_02028168
#define ResetSceneRuntimeGlobalsB target_02028198
#define ResetSceneRuntimeCounters target_020281ec
#define ResetSceneRuntimeStateA target_0202820c
#define ResetSceneRuntimeState target_02028250
#define ResetSceneRuntimeStateFlags target_0202828c
#define ResetSceneRuntimeStateB target_020282ac
#define ResetSceneRuntimeFieldsA target_020282f0
#define ResetSceneRuntimeFieldsB target_02028350
#define FillEmptyGroupSlots target_020289f0
#define SwapHalfwords_02028b58 target_02028b58
#define CountOccupiedEntries target_02029f0c
#define CountActiveRowEntries target_02029f40
#define SetMenuSlotHalfword target_0202a434
#define LoadLatestSave target_0202a80c
#define CallFreeSaveDataBuffer target_0202b1a4
#define LoadSaveArchiveResource target_0202b670
#define ReadSaveBlock target_0202c4e0
#define WriteSaveRecordToCard target_0202c600
#define ClearBuffer100 target_0202d760
#define DoNothing_0202d8d8 target_0202d8d8
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define ResetSceneRecordSlots target_020308a0
#define ClearTrackEntryFlags target_02032028
#define DoNothing_020321e4 target_020321e4
#define ResetScriptSceneResourcesOnInit target_02034c40
#define ResetScriptSceneResourcesOnShutdown target_02034c4c
#define NNS_FndAllocFromExpHeapEx target_02087ec8
#define NNS_FndFreeToExpHeap target_02087ef8
#define DisableDisplayCaptureMode target_0208fd44
#define GX_DispOn target_0208fd80
#define DC_FlushRange target_02093e28
#define OS_GetMacAddress target_02094c8c
#define MemFill32 target_02095568
#define FS_CancelFile target_02098ebc
#define FileReadAsync target_02098f04
#define FileRead target_02098f14
#define MemCopyBytes target_020a8c44
#define MemClear target_020b68d0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define LOBYTE(v) (((u8 *)&(v))[0])
#define HIBYTE(v) (((u8 *)&(v))[1])
#define LOWORD(v) (((u16 *)&(v))[0])
#define HIWORD(v) (((u16 *)&(v))[1])
#define LODWORD(v) (((u32 *)&(v))[0])
#define HIDWORD(v) (((u32 *)&(v))[1])
#define SBYTE1(v) (((s8 *)&(v))[1])
#define SBYTE2(v) (((s8 *)&(v))[2])
#define BYTE1(v) (((u8 *)&(v))[1])
#define BYTE2(v) (((u8 *)&(v))[2])
#define BYTE3(v) (((u8 *)&(v))[3])
#define SLOBYTE(v) (((s8 *)&(v))[0])
#define SLOWORD(v) (((s16 *)&(v))[0])
#define __PAIR64__(hi,lo) (((u64)(u32)(hi)<<32)|(u32)(lo))
#define __SPAIR64__(hi,lo) ((s64)__PAIR64__(hi,lo))
#define __PAIR32__(hi,lo) (((u32)(u16)(hi)<<16)|(u16)(lo))
extern int NextMicrogameRandomValue();
extern int WriteCartridgeBackupData();
extern int IsLidOrWorkerIdle();
extern int RetryCardOperation();
extern int InitLidCallbacks();
extern int InitLidState();
extern int EnterLidSleep();
extern int HandleLidStateChange();
extern int HandleOpenLid();
extern int WakeSubScreenFromLidClose();
extern int ConstructStreamBase();
extern int InitGameSystems();
extern int AttachSceneResource();
extern int InitializeSceneRuntime();
extern int ResetSceneRuntimeTimers();
extern int ResetSceneRuntimeGlobalsA();
extern int GetSaveBlockOffset();
extern int IsUnlockRowComplete();
extern int AddCollectedItem();
extern int SetGroupAndFindUnused();
extern int GetSaveRecordSize();
extern int IsValidArchiveHeader();
extern int IsObjectSlotUsed();
extern int CountActiveMicrogameObjects();
extern int GetObjectFrameTiles_02031498();
extern int GetObjectFrameTiles_020314c0();
extern int OS_CreateThread();
extern int OS_IsThreadTerminated();
extern int WakeThreadLocked();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int FS_OpenFile();
extern int FileResetSeekState();
extern int FS_WaitAsync();
extern int FS_SeekFile();
extern int FS_LoadOverlay();
extern int FS_UnloadOverlay();
extern int FsSyncCall_ba88();
extern int PM_GetBackLight();
extern int PM_SetLCDPower();
extern int WaitRtcCommand_c5c0();
extern int _s32_div_f();
extern int RuntimeU32Div();
extern int IsModeNot3();
extern int IsModeNot2();
extern int ReleaseTransferSceneResources();
extern int UnloadTransferOverlay();
extern signed char GetMicrogameObjectSlotOrder();
extern u8 target_01ffe200[];
extern u8 target_020b7b64[];
extern u8 target_020b7b6c[];
extern u8 target_020b7b78[];
extern u8 target_020b7b88[];
extern u8 target_020b7b98[];
extern u8 target_020b7ba8[];
extern u8 target_020b7bb8[];
extern u8 target_020b7bcc[];
extern u8 target_020b7be0[];
extern u8 target_020b7bf4[];
extern u8 target_020b7c08[];
extern u8 target_020b7c1c[];
extern u8 target_020b7c34[];
extern u8 target_020b7c4c[];
extern u8 target_020b7c64[];
extern u8 target_020b7c88[];
extern u8 target_020c0b54[];
extern u8 target_020c0b80[];
extern u8 target_020c0cbc[];
extern u8 target_020c0d10[];
extern u8 target_020c0df0[];
extern u8 target_020c94f4[];
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
extern u8 target_020ca010[];
extern u8 target_0219f920[];
extern u8 target_021a0a18[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0b70[];
extern u8 target_021a2760[];
extern u8 target_021a2b3c[];
extern u8 target_021a2b5c[];
extern u8 target_021a2d24[];
extern u8 target_021a33e0[];
extern u8 target_021a33ec[];
extern u8 target_021cad24[];
extern unsigned char GetTiledPixel4bpp();
extern unsigned char GetObjectAnimationByte();
extern unsigned int GetLatestDate();
extern unsigned short GetSaveGroupEntryValue();
extern unsigned short GetSaveGroupEntry();
extern unsigned short GetRecordStatPrimary();
extern unsigned short GetCurrentDayNumber();
extern void SeedMicrogameRandomState();
extern void FillBufferRange();
extern void SetCanvasPixel();
extern void ConstructResourceHandle();
extern void target_02001a88();
extern void FreeHeapLocked();
extern void DestructSceneBase();
extern void InitChannelTable();
extern void InitDeviceState();
extern void DoNothing_0200506c();
extern void InitSoundStreamHeapAndThread();
extern void ShutdownSoundSystem_02005d5c();
extern void ForwardLidCall_02006238();
extern void InitCartridgeDevice();
extern void StartCardWriteThread();
extern void StartCardLoadThread();
extern void WaitForDeviceWorkerThunk();
extern void WaitForDeviceWorker();
extern void CallIfEnabled();
extern void LoadSystemResourceFiles();
extern void FreeResourceHandle();
extern void InitPaletteBuffers();
extern void FreeDynamicBufferArray7();
extern void DoNothing_02008150();
extern void ResetBackgroundLayers();
extern void DestroyControlArray8();
extern void InitResourceBufferPool();
extern void ReloadMessageBank();
extern void FreeAllResourceSlots();
extern void ResetSceneRuntimeGlobals();
extern void ResetSceneRuntimeGlobalsB();
extern void ResetSceneRuntimeCounters();
extern void ResetSceneRuntimeStateA();
extern void ResetSceneRuntimeState();
extern void ResetSceneRuntimeStateFlags();
extern void ResetSceneRuntimeStateB();
extern void ResetSceneRuntimeFieldsA();
extern void ResetSceneRuntimeFieldsB();
extern void FillEmptyGroupSlots();
extern void SwapHalfwords_02028b58();
extern void CountOccupiedEntries();
extern void CountActiveRowEntries();
extern void SetMenuSlotHalfword();
extern void LoadLatestSave();
extern void CallFreeSaveDataBuffer();
extern void LoadSaveArchiveResource();
extern void ReadSaveBlock();
extern void WriteSaveRecordToCard();
extern void ClearBuffer100();
extern void DoNothing_0202d8d8();
extern void ComputeRecordChecksum();
extern void ComputeSaveRecordChecksum();
extern void ResetSceneRecordSlots();
extern void ClearTrackEntryFlags();
extern void DoNothing_020321e4();
extern void ResetScriptSceneResourcesOnInit();
extern void ResetScriptSceneResourcesOnShutdown();
extern void NNS_FndAllocFromExpHeapEx();
extern void NNS_FndFreeToExpHeap();
extern void DisableDisplayCaptureMode();
extern void GX_DispOn();
extern void DC_FlushRange();
extern void OS_GetMacAddress();
extern void MemFill32();
extern void FS_CancelFile();
extern void FileReadAsync();
extern void FileRead();
extern void MemCopyBytes();
extern void MemClear();

int  InitGameStartup(void *a1)
{
  int v3[3]; 

  *((u32 *)a1 + 5) = 0;
  WaitRtcCommand_c5c0(v3);
  SeedMicrogameRandomState(((void *)target_01ffe200), v3[2] + 60 * v3[1] + 3600 * v3[0]);
  InitCartridgeDevice(((void *)target_0219f920));
  InitLidCallbacks((int)((void *)target_021a2b3c));
  return InitGameSystems((int)a1, 0);
}
