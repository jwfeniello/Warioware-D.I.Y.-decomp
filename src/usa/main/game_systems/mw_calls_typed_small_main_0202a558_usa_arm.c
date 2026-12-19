/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetBuiltinSalesToday main_0202a558_usa_body
#define GetSlotSalesYesterday main_0202a570_usa_body
#define GetBuiltinSalesYesterday main_0202a588_usa_body
#define GetSlotSalesLastWeek main_0202a5e0_usa_body
#define GetBuiltinSalesLastWeek main_0202a5f8_usa_body
#define SetItemObtainedDay main_0202a688_usa_body
#define DestructAndReturnSelf_0202a7f8 main_0202a7f8_usa_call
#define CopyCreationToWorkBuffer main_0202b244_usa_call
#define KeepSavedCreationCopy main_0202b26c_usa_call
#define FreeSavedCreationCopy main_0202b2c0_usa_call
#define UpdateSavedCreationCopy main_0202b2ec_usa_call
#define LoadCreationFile main_0202bcd0_usa_call
#define StartCreationLoad main_0202bff0_usa_call
#define CloseSceneFileAndWaitDevice main_0202c1a4_usa_call
#define WriteSaveAndWait main_0202c25c_usa_call
#define ReadSaveBlock main_0202c4e0_usa_call
#define GetCreationSize main_0202d410_usa_body
#define ClearCreation main_0202d778_usa_call
#define DoNothing_0202d8d8 main_0202d8d8_usa_call
#define SetCreationHeaderChecksum main_0202d8dc_usa_call
#define SetCreationBodyChecksum main_0202d914_usa_call
#define ClampUnsigned_0202dcec main_0202dcec_usa_body
#define ClearGame main_0202e7c0_usa_call
#define StartGameBackground main_0202ea58_usa_call
#define WaitForDeviceWorker target_02007580
#define ValidateLoadedCreation target_0202d79c
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define ByteChecksum target_0202d3e8
#define FileResetSeekState target_02098dc0
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define StartBackupClear target_02007188
#define RetryCardOperation target_020076b4
#define GetSaveBlockOffset target_020285b4
#define StartCreationLoadFrom target_0202bef8
#define SwitchSaveCopy target_0202c2e8
#define FlushAndWriteSaveChecksum target_0202c364
#define InitGameSongPatterns target_020304f0
#define HasBackgroundPixels target_02030914
#define WakeThreadIfNotDone target_020933e0
#define FS_OpenFile target_02098d78
#define FS_WaitAsync target_02098dfc
#define FileRead target_02098f14
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int StartBackupClear();
extern int WaitForDeviceWorker();
extern int RetryCardOperation();
extern int GetSaveBlockOffset();
extern int target_0202b2c0();
extern int StartCreationLoadFrom();
extern int SwitchSaveCopy();
extern int FlushAndWriteSaveChecksum();
extern int ByteChecksum();
extern int target_0202d410();
extern int target_0202d778();
extern int ValidateLoadedCreation();
extern int InitGameSongPatterns();
extern int HasBackgroundPixels();
extern int WakeThreadIfNotDone();
extern int MemFill32();
extern int MemCopy32();
extern int FS_OpenFile();
extern int FileResetSeekState();
extern int FS_WaitAsync();
extern int FileRead();

int  GetBuiltinSalesToday(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3646);
}

int  GetSlotSalesYesterday(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 3826);
}

int  GetBuiltinSalesYesterday(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 4008);
}

int  GetSlotSalesLastWeek(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 8532);
}

int  GetBuiltinSalesLastWeek(int a1, int a2, int a3)
{
  if ( a2 != 0 )
    return 0;
  else
    return *(unsigned short *)(a1 + 2 * a3 + 8714);
}

int  SetItemObtainedDay(int a1, int a2, int a3, short a4)
{
  int result;

  result = a1 + 180 * a2 + 2 * a3 + 10240;
  *(u16 *)(result + 102) = a4;
  return result;
}

int  DestructAndReturnSelf_0202a7f8(int a1)
{
  target_0202b2c0();
  return a1;
}

int  CopyCreationToWorkBuffer(int a1, int a2, int a3)
{
  int v5;

  v5 = target_0202d410(a3);
  return MemCopy32(a2, a1 + 77824, v5);
}

int  KeepSavedCreationCopy(int a1, int a2, int a3)
{
  int result;
  int v7;

  result = *(u32 *)(a1 + 143360);
  if ( result == 0 )
  {
    *(u32 *)(a1 + 143360) = AllocWithFlags(0x10000u, 0);
    v7 = target_0202d410(a3);
    return MemCopy32(a2, *(u32 *)(a1 + 143360), v7);
  }
  return result;
}

int  FreeSavedCreationCopy(int a1)
{
  int result;

  result = *(u32 *)(a1 + 143360);
  if ( result != 0 )
  {
    FreeHeapLocked(result);
    *(u32 *)(a1 + 143360) = 0;
    return a1 + 143360;
  }
  return result;
}

int  UpdateSavedCreationCopy(int a1, int a2, int a3)
{
  int v5;

  v5 = target_0202d410(a3);
  return MemCopy32(a2, *(u32 *)(a1 + 143360), v5);
}

int  LoadCreationFile(int a1, int a2, int a3, int a4)
{
  int v8;

  target_0202d778(a2, a3);
  v8 = target_0202d410(a3);
  if ( FS_OpenFile(a1 + 166744, a4) != 0 )
  {
    RetryCardOperation((int)0x219f920u);
    FileRead(a1 + 166744, a2, v8);
    FileResetSeekState(a1 + 166744);
  }
  return ValidateLoadedCreation(a2, a3, 0);
}

int  StartCreationLoad(u32 *a1, int a2, int a3, int a4, int a5)
{
  return StartCreationLoadFrom(a1, a2, a3, a4, a5, (int)a1);
}

int  CloseSceneFileAndWaitDevice(int a1, int a2)
{
  int result;

  result = *(u32 *)(a1 + 166680);
  switch ( result )
  {
    case 1:
      FS_WaitAsync(a1 + 166744);
      FileResetSeekState(a1 + 166744);
      ValidateLoadedCreation(a2, *(u32 *)(a1 + 166668), 0);
      *(u32 *)(a1 + 166680) = 0;
      return a1 + 163840;
    case 2:
      WaitForDeviceWorker((int)0x219f920u);
      ValidateLoadedCreation(a2, *(u32 *)(a1 + 166668), 0);
      *(u32 *)(a1 + 166680) = 0;
      return a1 + 163840;
    case 3:
      WakeThreadIfNotDone(a1 + 166816);
      result = a1 + 163840;
      *(u32 *)(a1 + 166680) = 0;
      break;
    default:
      break;
  }
  return result;
}

int  WriteSaveAndWait(int a1)
{
  SwitchSaveCopy();
  WaitForDeviceWorker((int)0x219f920u);
  FlushAndWriteSaveChecksum(a1);
  return WaitForDeviceWorker((int)0x219f920u);
}

int  ReadSaveBlock(int a1, int a2)
{
  int v2;
  int result;
  int v5;
  int v6;

  v2 = *(u32 *)(a1 + 166692);
  result = -1;
  if ( v2 != -1 )
  {
    v5 = GetSaveBlockOffset(a2, (unsigned char)v2);
    v6 = target_0202d410(a2);
    return StartBackupClear((int)0x219f920u, v5, v6);
  }
  return result;
}

int  GetCreationSize(int a1)
{
  switch ( a1 )
  {
    case 0:
      return 0x10000;
    case 1:
      return 0x2000;
    case 2:
      return 14336;
    default:
      return 0;
  }
}

int  ClearCreation(int a1, int a2)
{
  int v3;

  v3 = target_0202d410(a2);
  return MemFill32(0, a1, v3);
}

void DoNothing_0202d8d8(void)
{
}

int  SetCreationHeaderChecksum(u32 *a1)
{
  int v2;
  int v3;
  int result;

  v2 = a1[5];
  v3 = a1[1];
  a1[4] = 0;
  a1[5] = 0;
  a1[1] = 0;
  result = ByteChecksum((int)a1, 0x100u);
  a1[4] = result;
  a1[5] = v2;
  a1[1] = v3;
  return result;
}

int  SetCreationBodyChecksum(int a1)
{
  int v2;
  int v3;
  int v4;
  int result;

  v2 = *(u32 *)(a1 + 16);
  v3 = *(u32 *)(a1 + 4);
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 20) = 0;
  *(u32 *)(a1 + 4) = 0;
  v4 = target_0202d410(*(unsigned char *)(a1 + 164));
  result = ByteChecksum(a1 + 256, v4 - 256);
  *(u32 *)(a1 + 20) = result;
  *(u32 *)(a1 + 16) = v2;
  *(u32 *)(a1 + 4) = v3;
  return result;
}

unsigned int  ClampUnsigned_0202dcec(unsigned int result, unsigned int a2, unsigned int a3)
{
  if ( result < a2 )
    result = a2;
  if ( result > a3 )
    return a3;
  return result;
}

int  ClearGame(int a1)
{
  MemFill32(0, a1, 0x10000);
  return InitGameSongPatterns(a1);
}

int  StartGameBackground(int a1)
{
  if ( HasBackgroundPixels() != 0 )
    return 0;
  MemFill32(0xeeeeeeeeu, a1 + 256, 12288);
  *(u8 *)(a1 + 12545) = 0;
  return 1;
}
