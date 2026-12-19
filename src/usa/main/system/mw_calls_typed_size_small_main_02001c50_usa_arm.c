/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdvanceSequenceCounter main_02001c50_usa_call
#define WrapByteRange main_02005000_usa_call
#define ShutdownSoundSystem_02005d5c main_02005d5c_usa_call
#define StartBackupRead main_02006ec8_usa_call
#define StartBackupClear main_02007188_usa_call
#define StartBackupWrite main_020074dc_usa_call
#define InitPaletteBuffers main_02007de0_usa_call
#define FreeDynamicBufferArray7 main_02007e24_usa_call
#define BeginBackupRequest target_0200772c
#define OS_CreateThread target_02093140
#define WakeThreadLocked target_020934dc
#define FreeSoundDataBuffers target_02005e68
#define StopSoundAndFreeBuffer target_020061c8
#define AllocDynamicBuffer target_02007994
#define FreeDynamicBuffer target_020079c0
#define FillPaletteBuffer target_020079ec
#define ShutdownSoundSystem_0208bf78 target_0208bf78
#define ReleaseHandle_0208dba4 target_0208dba4
#define NNS_SndHeapClear target_0208dbbc
#define SoundFrameUpdate target_0208f04c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int FreeSoundDataBuffers();
extern int StopSoundAndFreeBuffer();
extern int BeginBackupRequest();
extern int AllocDynamicBuffer();
extern int FreeDynamicBuffer();
extern int FillPaletteBuffer();
extern int ShutdownSoundSystem_0208bf78();
extern int ReleaseHandle_0208dba4();
extern int NNS_SndHeapClear();
extern int SoundFrameUpdate();
extern int OS_CreateThread();
extern int WakeThreadLocked();

u32 * AdvanceSequenceCounter(u32 *result, int a2)
{
  int v2;
  int v3;

  v2 = result[1];
  if ( v2 == -1 )
  {
    ++result[2];
    result[4] = result[3];
    v3 = result[3] + a2;
  }
  else
  {
    *result = v2;
    result[1] = -1;
    v3 = 0;
    result[2] = 0;
  }
  result[3] = v3;
  return result;
}

int  WrapByteRange(int result)
{
  while ( result > 255 )
    result -= 256;
  while ( result < 0 )
    result += 256;
  return result;
}

int  ShutdownSoundSystem_02005d5c(int a1)
{
  int v2;
  int i;
  int v4;
  int result;
  u32 *v6;

  ShutdownSoundSystem_0208bf78();
  v2 = StopSoundAndFreeBuffer(a1);
  SoundFrameUpdate(v2);
  FreeSoundDataBuffers(a1);
  for ( i = 0; i < 3; ++i )
  {
    v4 = a1 + 4 * i;
    result = *(u32 *)(v4 + 872496);
    v6 = (u32 *)(v4 + 872496);
    if ( result != 0 )
    {
      NNS_SndHeapClear();
      result = ReleaseHandle_0208dba4(*v6);
      *v6 = 0;
    }
  }
  return result;
}

int  StartBackupRead(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    BeginBackupRequest();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    OS_CreateThread(v4 + 3, 0x2006c44u, v4, v4 + 1075, 4096, 19);
    return WakeThreadLocked(v4 + 3);
  }
  return result;
}

int  StartBackupClear(int result, int a2, int a3)
{
  u32 *v3;

  v3 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    BeginBackupRequest();
    *v3 = 0;
    v3[1] = a2;
    v3[2] = a3;
    OS_CreateThread(v3 + 3, 0x2006c70u, v3, v3 + 1075, 4096, 19);
    return WakeThreadLocked(v3 + 3);
  }
  return result;
}

int  StartBackupWrite(int result, int a2, int a3, int a4)
{
  u32 *v4;

  v4 = (u32 *)result;
  if ( *(u8 *)(result + 4304) != 0 )
  {
    BeginBackupRequest();
    *v4 = a3;
    v4[1] = a2;
    v4[2] = a4;
    OS_CreateThread(v4 + 3, 0x2006c18u, v4, v4 + 1075, 4096, 19);
    return WakeThreadLocked(v4 + 3);
  }
  return result;
}

int  InitPaletteBuffers(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
  {
    AllocDynamicBuffer(a1 + 12 * i, 256);
    result = FillPaletteBuffer(a1 + 12 * i, 0);
  }
  return result;
}

int  FreeDynamicBufferArray7(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 7; ++i )
    result = FreeDynamicBuffer(a1 + 12 * i);
  return result;
}
