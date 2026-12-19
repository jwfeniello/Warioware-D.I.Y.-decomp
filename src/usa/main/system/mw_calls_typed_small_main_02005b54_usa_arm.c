/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitSoundHandle main_02005b54_usa_call
#define DestroySoundHandle main_02005b70_usa_call
#define StopSoundHandle_02005be0 main_02005be0_usa_call
#define AlignSoundBuffer main_02005ca0_usa_body
#define ResetMenuSoundState main_02005f8c_usa_call
#define ClearSoundHeap main_02006014_usa_call
#define StopSoundAndFreeBuffer main_020061c8_usa_call
#define DestroySoundSubsystem main_02006bfc_usa_call
#define ConstructBackupDevice main_02006c98_usa_body
#define ZeroSixWords main_020077e8_usa
#define DestroyAndReturn_02007808 main_02007808_usa_call
#define FreeResourceHandle main_02007894_usa_call
#define ConstructPaletteResource main_02007930_usa_body
#define DestructPaletteResource main_0200794c_usa_call
#define DestroyDynamicBuffer main_0200796c_usa_call
#define AllocDynamicBuffer main_02007994_usa_call
#define FreeDynamicBuffer main_020079c0_usa_call
#define LoadPaletteData main_02007a08_usa_call
#define LoadPaletteResourceAt main_02007a24_usa_call
#define SetupSpriteWithResource main_02007a40_usa_call
#define FreeHeapLocked target_0200274c
#define GetSoundHeap target_02006248
#define ReleaseHandle_0208c230 target_0208c230
#define NNS_SndHandleReleaseSeq target_0208c348
#define AllocWithFlags target_02002730
#define OperatorDelete_02002878 target_02002878
#define RetryCardOperation target_020076b4
#define ClearWord target_0208c33c
#define NNS_SndHeapClear target_0208dbbc
#define SetSoundParamsLocked target_0208f148
#define CopyHalfwords target_020954f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int AllocWithFlags();
extern int FreeHeapLocked();
extern int OperatorDelete_02002878();
extern int GetSoundHeap();
extern int RetryCardOperation();
extern int target_02007894();
extern int target_020079c0();
extern int target_02007a08();
extern int ReleaseHandle_0208c230();
extern int ClearWord();
extern int NNS_SndHandleReleaseSeq();
extern int NNS_SndHeapClear();
extern int SetSoundParamsLocked();
extern int CopyHalfwords();

int  InitSoundHandle(int a1)
{
  ClearWord();
  *(u8 *)(a1 + 4) = 0;
  return a1;
}

int  DestroySoundHandle(int a1)
{
  NNS_SndHandleReleaseSeq();
  return a1;
}

int  StopSoundHandle_02005be0(int a1)
{
  ReleaseHandle_0208c230();
  *(u8 *)(a1 + 4) = 0;
  return 0;
}

int  AlignSoundBuffer(int result)
{
  *(u32 *)(result + 4128) = (result + 31) & 0xFFFFFFE0;
  return result;
}

int  ResetMenuSoundState(int a1)
{
  ReleaseHandle_0208c230(a1 + 872672);
  *(u8 *)(a1 + 872658) = 0;
  return a1 + 872448;
}

int  ClearSoundHeap(int a1, int a2)
{
  int result;
  int v5;

  result = GetSoundHeap(a1, a2);
  if ( result != 0 )
  {
    RetryCardOperation(0x219f920u);
    v5 = GetSoundHeap(a1, a2);
    return NNS_SndHeapClear(v5);
  }
  return result;
}

int  StopSoundAndFreeBuffer(u32 *a1)
{
  int result;

  SetSoundParamsLocked(0, 0);
  a1[218172] = 0;
  a1[218173] = 0;
  result = a1[218123];
  if ( result != 0 )
  {
    FreeHeapLocked(result);
    a1[218123] = 0;
    return (int)(a1 + 218112);
  }
  return result;
}

int  DestroySoundSubsystem(int a1)
{
  NNS_SndHandleReleaseSeq(a1 + 872672);
  return a1;
}

int  ConstructBackupDevice(int result)
{
  *(u32 *)(result + 4300) = 0;
  *(u8 *)(result + 4304) = 0;
  *(u8 *)(result + 4305) = 0;
  return result;
}

void ZeroSixWords(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

int  DestroyAndReturn_02007808(int a1)
{
  target_02007894();
  return a1;
}

int  FreeResourceHandle(int *a1)
{
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;
  int result;

  v2 = *a1;
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    *a1 = 0;
  }
  v3 = a1[1];
  if ( v3 != 0 )
  {
    FreeHeapLocked(v3);
    a1[1] = 0;
  }
  v4 = a1[2];
  if ( v4 != 0 )
  {
    FreeHeapLocked(v4);
    a1[2] = 0;
  }
  v5 = a1[3];
  if ( v5 != 0 )
  {
    FreeHeapLocked(v5);
    a1[3] = 0;
  }
  v6 = a1[4];
  if ( v6 != 0 )
  {
    FreeHeapLocked(v6);
    a1[4] = 0;
  }
  result = a1[5];
  if ( result != 0 )
  {
    FreeHeapLocked(result);
    a1[5] = 0;
    return 0;
  }
  return result;
}

void ConstructPaletteResource(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20bffacu;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u16 *)(arg0 + 8u) = 0u;
}

u32 * DestructPaletteResource(u32 *a1)
{
  *a1 = 0x20bffacu;
  target_020079c0();
  return a1;
}

u32 * DestroyDynamicBuffer(u32 *a1)
{
  *a1 = 0x20bffacu;
  target_020079c0();
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  AllocDynamicBuffer(int a1, short a2)
{
  int result;

  target_020079c0();
  *(u16 *)(a1 + 8) = 2 * a2;
  result = AllocWithFlags(*(unsigned short *)(a1 + 8), 0);
  *(u32 *)(a1 + 4) = result;
  return result;
}

int  FreeDynamicBuffer(int a1)
{
  int v2;

  v2 = *(u32 *)(a1 + 4);
  if ( v2 != 0 )
  {
    FreeHeapLocked(v2);
    *(u32 *)(a1 + 4) = 0;
  }
  *(u16 *)(a1 + 8) = 0;
  return 0;
}

int  LoadPaletteData(int a1, int a2, int a3, int a4, int a5)
{
  return CopyHalfwords(a3 + a4, *(u32 *)(a1 + 4) + a2, a5);
}

int  LoadPaletteResourceAt(int a1, int a2, int a3)
{
  return target_02007a08(a1, a2, *(u32 *)(a3 + 4), 0, *(unsigned short *)(a3 + 8));
}

int  SetupSpriteWithResource(int a1, int a2, int a3, int a4, int a5)
{
  return target_02007a08(a1, a2, *(u32 *)(a3 + 4), a4, a5);
}
