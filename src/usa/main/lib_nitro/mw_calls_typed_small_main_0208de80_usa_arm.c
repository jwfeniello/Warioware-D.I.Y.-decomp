/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithLockAndRestore main_0208de80_usa_call
#define SeqDisposeCallback main_0208e61c_usa_call
#define BankDisposeCallback main_0208e644_usa_call
#define WaveArcDisposeCallback main_0208e674_usa_call
#define WaveArcTableDisposeCallback main_0208e6a4_usa_call
#define SingleWaveDisposeCallback main_0208e6c4_usa_call
#define PlaySoundById main_0208e930_usa_call
#define RemoveListEntriesWithTag main_0208ef5c_usa_call
#define LockedListRemove main_0208efcc_usa_call
#define NothingProc main_0208f204_usa_call
#define GetValidTableEntry main_0208f59c_usa_body
#define ClearQuad_0208f5dc main_0208f5dc_usa
#define InitSoundChannel main_0208f5f4_usa_call
#define LerpByCounter main_0208f61c_usa_call
#define HwDivide64ThenConvert main_0208f6d8_usa_call
#define FX_Inv main_0208f6e8_usa_call
#define FX_DivAsync main_0208f7c0_usa_body
#define DoNothing_0208fbc0 main_0208fbc0_usa_call
#define SetSubBgMode main_0208fe30_usa_body
#define ResetVramBankState main_0208fe74_usa_body
#define DisposeCallback target_0208e5c4
#define NNS_FndGetNextListObject target_0208783c
#define FX_GetDivResult target_0208f72c
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define SendSoundCommand20_020961d4 target_020961d4
#define SND_DestroyWaveArc target_02096dc8
#define NNS_FndRemoveListObject target_020877dc
#define NNS_SndArcGetSeqInfo target_0208d784
#define StartSeq target_0208eaa4
#define FX_InvAsync target_0208f764
#define SendSoundCommand1E target_02096194
#define SendSoundCommand1F target_020961b4
#define SND_FlushCommand target_020965f4
#define SND_WaitForCommandProc target_020967b0
#define GetSoundStatusLocked target_0209681c
#define SND_DestroyBank target_02096d30
#define SND_SetWaveDataAddress target_02096fe8
#define SND_GetWaveDataAddress target_0209701c
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_020876d4();
extern int NNS_FndRemoveListObject();
extern int NNS_FndGetNextListObject();
extern int NNS_SndArcGetSeqInfo();
extern int DisposeCallback();
extern int StartSeq();
extern int target_0208efcc();
extern int target_0208f61c();
extern int FX_GetDivResult();
extern int FX_InvAsync();
extern int target_0208f7c0();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int SendSoundCommand1E();
extern int SendSoundCommand1F();
extern int SendSoundCommand20_020961d4();
extern int SND_FlushCommand();
extern int SND_WaitForCommandProc();
extern int GetSoundStatusLocked();
extern int SND_DestroyBank();
extern int SND_DestroyWaveArc();
extern int SND_SetWaveDataAddress();
extern int SND_GetWaveDataAddress();
extern int _s32_div_f();

int  CallWithLockAndRestore(int a1)
{
  int v1;

  v1 = GetSoundStatusLocked(a1);
  SND_FlushCommand(1);
  return SND_WaitForCommandProc(v1);
}

int  SeqDisposeCallback(int a1, int a2, int a3, unsigned int a4)
{
  DisposeCallback(a1, a3, a4);
  return SendSoundCommand1E(a1, a1 + a2);
}

int  BankDisposeCallback(int a1, int a2, int a3, unsigned int a4)
{
  DisposeCallback(a1, a3, a4);
  SendSoundCommand1F(a1, a1 + a2);
  return SND_DestroyBank(a1);
}

int  WaveArcDisposeCallback(int a1, int a2, int a3, unsigned int a4)
{
  DisposeCallback(a1, a3, a4);
  SendSoundCommand20_020961d4(a1, a1 + a2);
  return SND_DestroyWaveArc(a1);
}

int  WaveArcTableDisposeCallback(int a1, int a2, int a3, unsigned int a4)
{
  DisposeCallback(a1, a3, a4);
  return SND_DestroyWaveArc(a1);
}

int  SingleWaveDisposeCallback(int a1, int a2, int a3, int a4)
{
  if ( a1 == SND_GetWaveDataAddress(a3, a4) )
    SND_SetWaveDataAddress(a3, a4, 0);
  return SendSoundCommand20_020961d4(a1, a1 + a2);
}

int  PlaySoundById(int a1, int a2)
{
  int v4;

  v4 = NNS_SndArcGetSeqInfo(a2);
  if ( v4 != 0 )
    return StartSeq(
             a1,
             *(unsigned char *)(v4 + 9),
             *(unsigned short *)(v4 + 4),
             *(unsigned char *)(v4 + 8),
             v4,
             a2);
  else
    return 0;
}

int  RemoveListEntriesWithTag(unsigned short *a1, int a2)
{
  int v4;
  int v5;
  int v6;

  v4 = DisableIrq(a1);
  v5 = NNS_FndGetNextListObject(a1, 0);
  if ( v5 != 0 )
  {
    do
    {
      v6 = NNS_FndGetNextListObject(a1, v5);
      if ( *(u32 *)(v5 + 8) == a2 )
      {
        NNS_FndRemoveListObject((int)a1, v5);
        target_0208efcc(v5);
      }
      v5 = v6;
    }
    while ( v6 != 0 );
  }
  return SetIrqDisableBit(v4);
}

int  LockedListRemove(int a1)
{
  int v2;

  v2 = DisableIrq(a1);
  target_020876d4((int)0x21d393cu, a1);
  return SetIrqDisableBit(v2);
}

void NothingProc(void)
{
}

int  GetValidTableEntry(int a1, int a2)
{
  int result;
  int v3;
  int v4;

  if ( a2 < 0 )
    return 0;
  if ( (unsigned int)a2 >= *(u32 *)(a1 + 28) )
    return 0;
  v3 = 12 * a2;
  v4 = *(u32 *)(a1 + 32 + 12 * a2);
  result = a1 + 32 + v3;
  if ( v4 == -1 )
    return 0;
  return result;
}

void ClearQuad_0208f5dc(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

int  InitSoundChannel(u32 *a1, int a2, int a3)
{
  *a1 = target_0208f61c(a1);
  a1[1] = a2;
  a1[3] = a3;
  a1[2] = 0;
  return 0;
}

int  LerpByCounter(int *a1)
{
  int v1;
  int v2;
  int v4;

  v1 = a1[3];
  v2 = a1[2];
  if ( v2 >= v1 )
    return a1[1];
  v4 = *a1;
  return v4 + _s32_div_f(v2 * (a1[1] - *a1), v1);
}

int HwDivide64ThenConvert()
{
  int v0;

  v0 = target_0208f7c0();
  return FX_GetDivResult(v0);
}

int FX_Inv()
{
  int v0;

  v0 = FX_InvAsync();
  return FX_GetDivResult(v0);
}

void FX_DivAsync(u32 arg0, u32 arg1)
{
    *(volatile u16 *)0x4000280u = 1u;
    *(volatile u32 *)(0x4000280u + 0x10u) = 0u;
    *(volatile u32 *)(0x4000280u + 0x14u) = arg0;
    *(volatile u32 *)(0x4000280u + 0x18u) = arg1;
    *(volatile u32 *)(0x4000280u + 0x1cu) = 0u;
}

void DoNothing_0208fbc0(void)
{
}

u32 SetSubBgMode(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x4001000u;
    *(volatile u32 *)0x4001000u = ((v0 & ~7u) | arg0);
    return ((v0 & ~7u) | arg0);
}

u32 ResetVramBankState(void)
{
    *(volatile u16 *)0x21d45a0u = 0u;
    *(volatile u16 *)(0x21d45a0u + 2u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 4u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 6u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 8u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xau) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xcu) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0xeu) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x10u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x12u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x14u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x16u) = 0u;
    *(volatile u16 *)(0x21d45a0u + 0x18u) = 0u;
    *(volatile u32 *)0x4000240u = 0u;
    *(volatile u8 *)(0x4000240u + 4u) = 0u;
    *(volatile u8 *)(0x4000240u + 5u) = 0u;
    *(volatile u8 *)(0x4000240u + 6u) = 0u;
    *(volatile u16 *)(0x4000240u + 8u) = 0u;
    return 0x21d45a0u;
}
