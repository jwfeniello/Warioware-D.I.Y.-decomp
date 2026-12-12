/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPendingSaveOperation main_0202c010_usa_mode_action
#define WaitForDeviceWorkerThunk target_0200754c
#define FS_CancelFile target_02098ebc
#define WaitForDeviceWorker target_02007580
#define RetryCardOperation target_020076b4
#define LoadSaveArchiveResource target_0202b670
#define ReadSaveBlock target_0202c4e0
#define WriteSaveRecordToCard target_0202c600
#define ClearBuffer100 target_0202d760
#define DoNothing_0202d8d8 target_0202d8d8
#define IsValidArchiveHeader target_0202da58
#define ResetSceneRecordSlots target_020308a0
#define ClearTrackEntryFlags target_02032028
#define DoNothing_020321e4 target_020321e4
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define FileResetSeekState target_02098dc0
#define FS_WaitAsync target_02098dfc
#define FileReadAsync target_02098f04
#define FileRead target_02098f14
#define FS_SeekFile target_02098f24
#define CallWithGlobalField target_0202d360
#define GetRecordStatPrimary target_0202a5a0
#define IsLidOrWorkerIdle target_02007558
#define GetSaveGroupEntryValue target_0202a350
#define SetGroupAndFindUnused target_0202c4b0
#define OS_IsThreadTerminated target_02093410
#define FS_OpenFile target_02098d78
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 WaitForDeviceWorkerThunk();
 WaitForDeviceWorker();
 RetryCardOperation();
 LoadSaveArchiveResource();
 ReadSaveBlock();
 WriteSaveRecordToCard();
 ClearBuffer100();
 DoNothing_0202d8d8();
 IsValidArchiveHeader();
 ResetSceneRecordSlots();
 ClearTrackEntryFlags();
 DoNothing_020321e4();
 OS_CreateThread();
 WakeThreadLocked();
 FileResetSeekState();
 FS_WaitAsync();
 FS_CancelFile();
 FileReadAsync();
 FileRead();
 FS_SeekFile();
extern M2C_UNK CallWithGlobalField;
extern M2C_UNK target_0219f920;
extern M2C_UNK target_021a33e0;
extern M2C_UNK target_021a33ec;
extern M2C_UNK target_021cad24;
extern s32 GetRecordStatPrimary();
s32 IsLidOrWorkerIdle();
s32 GetSaveGroupEntryValue();
s32 SetGroupAndFindUnused();
s32 OS_IsThreadTerminated();
s32 FS_OpenFile();

void CancelPendingSaveOperation(void *arg0) {
    s32 temp_r1;

    temp_r1 = M2C_FIELD(arg0, s32 *, 0x28B18);
switch(temp_r1){case 1:FS_CancelFile(arg0 + 0x28B58);return;case 2:WaitForDeviceWorkerThunk(&target_0219f920);return;case 3:break;}}
