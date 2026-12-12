/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CountActiveRuleEntries main_0202de40_usa_variable_lifetimes
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define GetUtf8SequenceLength target_020011ec
#define WriteCartridgeBackupData target_02006f38
#define IsLidOrWorkerIdle target_02007558
#define GetTiledPixelAddress_0200811c target_0200811c
#define GetSaveBlockOffset target_020285b4
#define SetGroupAndFindUnused target_0202c4b0
#define GetSaveRecordSize target_0202d410
#define ValidateRecordChecksum target_0202d95c
#define CopySaveRecordWithChecksum target_0202d9d4
#define IsValidArchiveHeader target_0202da58
#define RebuildObjectOrder target_0202e804
#define CreateMicrogameObject target_0202ea98
#define CreateObjectAnimation target_0202ed94
#define AppendAnimationFrame target_0202eed8
#define IsObjectSlotUsed target_02030964
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectFrameTiles_020314c0 target_020314c0
#define IsMicrogameObjectNameTaken target_0203187c
#define IsObjectAnimationNameTaken target_020318e8
#define OS_CreateThread target_02093140
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define FileResetSeekState target_02098dc0
#define FS_WaitAsync target_02098dfc
#define WaitRtcCommand_c518 target_0209c588
#define RTC_ConvertDateToDay target_0209cd70
#define Strlen_020ab40c target_020ab40c
#define strncmp target_020ab684
#define _s32_div_f target_020b3f68
#define GetMessageString target_0200c3cc
#define GetMicrogameObjectSlotOrder target_02031618
#define GetTiledPixel4bpp target_0202ccb8
#define GetAnimationSlotByte15 target_0202e5f0
#define GetObjectAnimationByte target_02030fec
#define ByteChecksum target_0202d3e8
#define GetCurrentDayNumber target_0202d37c
#define GetObjectTotalCapacity target_02031188
#define GetObjectFrameTileCount target_0203127c
#define FindEndOfObjectTiles target_020312bc
#define GetFreeObjectTileCount target_0203135c
#define DestructImageBuffer target_01ff81fc
#define ConstructImageBuffer target_01ff81c4
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define SetCanvasPixel target_01ff89bc
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define StartCardWriteThread target_02007188
#define StartCardLoadThread target_020074dc
#define WaitForDeviceWorkerThunk target_0200754c
#define WaitForDeviceWorker target_02007580
#define FillEmptyGroupSlots target_020289f0
#define SetMenuSlotHalfword target_0202a434
#define ReadSaveBlock target_0202c4e0
#define WriteSaveRecordToCard target_0202c600
#define DrawScaledObjectFrame target_0202ce24
#define WriteRuleBits target_0202d610
#define ComputeRecordChecksum target_0202d8dc
#define ComputeSaveRecordChecksum target_0202d914
#define SetAnimationSlotByte target_0202e5d4
#define CopyRuleEntries target_0202f5a8
#define ClearMicrogameScriptData target_020302c0
#define InitBothTrackEntries target_020304f0
#define CopyNameWithCyclingSuffix target_02031964
#define CopyNameWithAlternateSuffix target_02031a70
#define ClearAndInitTrackData target_02031ebc
#define DC_FlushRange target_02093e28
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
#define RegisterGraphicsResourceData target_02095860
#define FS_CancelFile target_02098ebc
#define strncpy target_020ab4f0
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
extern int GetUtf8SequenceLength();
extern int WriteCartridgeBackupData();
extern int IsLidOrWorkerIdle();
extern int GetTiledPixelAddress_0200811c();
extern int GetSaveBlockOffset();
extern int SetGroupAndFindUnused();
extern int GetSaveRecordSize();
extern int ValidateRecordChecksum();
extern int CopySaveRecordWithChecksum();
extern int IsValidArchiveHeader();
extern int target_0202de40();
extern int RebuildObjectOrder();
extern int CreateMicrogameObject();
extern int CreateObjectAnimation();
extern int AppendAnimationFrame();
extern int target_0202f5e8();
extern int IsObjectSlotUsed();
extern int IsObjectRuleSlotUsed();
extern int CountActiveMicrogameObjects();
extern int GetObjectAnimationByte16();
extern int GetObjectFrameTiles_02031498();
extern int GetObjectFrameTiles_020314c0();
extern int IsMicrogameObjectNameTaken();
extern int IsObjectAnimationNameTaken();
extern int OS_CreateThread();
extern int OS_IsThreadTerminated();
extern int WakeThreadLocked();
extern int FileResetSeekState();
extern int FS_WaitAsync();
extern int WaitRtcCommand_c518();
extern int RTC_ConvertDateToDay();
extern int Strlen_020ab40c();
extern int strncmp();
extern int _s32_div_f();
extern signed char * GetMessageString();
extern signed char GetMicrogameObjectSlotOrder();
extern unsigned char GetTiledPixel4bpp();
extern unsigned char GetAnimationSlotByte15();
extern unsigned char GetObjectAnimationByte();
extern unsigned int ByteChecksum();
extern unsigned int ReadRuleBits();
extern unsigned int ClampUnsigned_0202dcec();
extern unsigned short GetCurrentDayNumber();
extern unsigned short GetObjectTotalCapacity();
extern unsigned short GetObjectFrameTileCount();
extern unsigned short FindEndOfObjectTiles();
extern unsigned short GetFreeObjectTileCount();
extern void * DestructImageBuffer();
extern void ConstructImageBuffer();
extern void InitCanvasSurface();
extern void FillBufferRange();
extern void SetCanvasPixel();
extern void AllocWithFlags();
extern void FreeHeapLocked();
extern void StartCardWriteThread();
extern void StartCardLoadThread();
extern void WaitForDeviceWorkerThunk();
extern void WaitForDeviceWorker();
extern void FillEmptyGroupSlots();
extern void SetMenuSlotHalfword();
extern void ReadSaveBlock();
extern void WriteSaveRecordToCard();
extern void DrawScaledObjectFrame();
extern void WriteRuleBits();
extern void ComputeRecordChecksum();
extern void ComputeSaveRecordChecksum();
extern void SetAnimationSlotByte();
extern void CopyRuleEntries();
extern void ClearMicrogameScriptData();
extern void InitBothTrackEntries();
extern void CopyNameWithCyclingSuffix();
extern void CopyNameWithAlternateSuffix();
extern void ClearAndInitTrackData();
extern void DC_FlushRange();
extern void MemFill32();
extern void MemCopy32();
extern void MemFill32_0209561c();
extern void MemCopyAsm();
extern void RegisterGraphicsResourceData();
extern void FS_CancelFile();
extern void strncpy();
extern void MemClear();

int  CountActiveRuleEntries(int a1)
{
  int v2; 
  int v1; 
  unsigned int v3; 

  v1 = 0;
  v2 = a1 + 48;
  while ( v1 < 6 )
  {
    v3 = ReadRuleBits(v2 + 12 * v1, 0, 4);
    if ( ClampUnsigned_0202dcec(v3, 0, 7u) == 0 )
      break;
    ++v1;
  }
  return v1;
}
