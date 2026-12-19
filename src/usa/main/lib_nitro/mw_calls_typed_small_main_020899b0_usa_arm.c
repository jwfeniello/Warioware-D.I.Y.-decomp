/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitAffineIdentity main_020899b0_usa_call
#define SetAnimationWithSequence main_02089ac8_usa_call
#define SetAnimationAndReset main_02089b04_usa_call
#define UpdateNodeIfChanged main_02089b1c_usa_call
#define ResetNodeAndUpdate main_02089b3c_usa_call
#define InitNodeWithParams main_02089ed8_usa_call
#define ReadU16Advance main_0208bdbc_usa_body
#define ProcessSoundUpdateLocked main_0208bf3c_usa_call
#define ShutdownSoundSystem_0208bf78 main_0208bf78_usa_call
#define StopAllSoundsAndReset main_0208bfcc_usa_call
#define NNS_SndHandleInit main_0208c33c_usa
#define NNSi_SndPlayerAllocHeap main_0208c7e0_usa_call
#define InsertPrioList main_0208c8cc_usa_call
#define AllocSeqPlayer main_0208c958_usa_call
#define ReleaseSoundTrack main_0208cc6c_usa_call
#define ResetSoundGlobals main_0208cd74_usa
#define GetGlobal021d38f0 main_0208d774_usa
#define SetChannelField14 main_0208daf4_usa
#define ClearField8C main_0208db10_usa
#define ClearField84 main_0208db1c_usa
#define ClearField88 main_0208db28_usa
#define ReleaseHandle_0208dba4 main_0208dba4_usa_call
#define NNS_SndHeapSaveState main_0208dce0_usa_call
#define AllocAndAppendListNode main_0208de44_usa_call
#define NNS_FndGetNextListObject target_0208783c
#define NNS_FndRemoveListObject target_020877dc
#define ApplyCurrentAnimResult_ target_020899d8
#define SND_FlushCommand target_020965f4
#define NNS_SndHeapClear target_0208dbbc
#define SND_StopTimer target_02095ffc
#define SND_WaitForCommandProc target_020967b0
#define GetSoundStatusLocked target_0209681c
#define NNS_FndInsertListObject target_02087778
#define NNS_FndDestroyFrmHeap target_020880d0
#define NNS_FndAllocFromFrmHeapEx target_020880dc
#define NNS_FndRecordStateForFrmHeap target_0208813c
#define NNS_FndFreeByStateToFrmHeap target_0208818c
#define NNS_G2dTickAnimCtrl target_02088784
#define InitAnimationState target_02088954
#define NNS_G2dResetAnimCtrlState target_020889ac
#define SetField1CAndUpdate target_02088a0c
#define ClearLockBit target_0208c110
#define NNS_SndPlayerStopSeqAll target_0208c29c
#define NNSi_SndPlayerMain target_0208c514
#define ForceStopSeq target_0208c920
#define NNSi_SndCaptureMain target_0208cd8c
#define NNSi_SndCaptureStop target_0208d180
#define NNSi_SndCaptureBeginSleep target_0208d270
#define CallWithZeroArg_0208de00 target_0208de00
#define NNS_SndArcStrmStopAll target_0208ec64
#define NNSi_SndArcStrmMain target_0208eca8
#define Fill16 target_020954c8
#define SendSoundCommand16 target_0209628c
#define SND_RecvCommandReply target_02096424
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_020876d4();
extern int NNS_FndInsertListObject();
extern int NNS_FndRemoveListObject();
extern int NNS_FndGetNextListObject();
extern int NNS_FndDestroyFrmHeap();
extern int NNS_FndAllocFromFrmHeapEx();
extern int NNS_FndRecordStateForFrmHeap();
extern int NNS_FndFreeByStateToFrmHeap();
extern int NNS_G2dTickAnimCtrl();
extern int InitAnimationState();
extern int NNS_G2dResetAnimCtrlState();
extern int SetField1CAndUpdate();
extern int target_020899a0();
extern int ApplyCurrentAnimResult_();
extern int target_02089b04();
extern int target_02089ec0();
extern int ClearLockBit();
extern int NNS_SndPlayerStopSeqAll();
extern int NNSi_SndPlayerMain();
extern int target_0208c8cc();
extern int ForceStopSeq();
extern int NNSi_SndCaptureMain();
extern int NNSi_SndCaptureStop();
extern int NNSi_SndCaptureBeginSleep();
extern int NNS_SndHeapClear();
extern int CallWithZeroArg_0208de00();
extern int target_0208de44();
extern int NNS_SndArcStrmStopAll();
extern int NNSi_SndArcStrmMain();
extern int Fill16();
extern int SND_StopTimer();
extern int SendSoundCommand16();
extern int SND_RecvCommandReply();
extern int SND_FlushCommand();
extern int SND_WaitForCommandProc();
extern int GetSoundStatusLocked();

int  InitAffineIdentity(int a1)
{
  Fill16(0, a1 + 4, 24);
  *(u32 *)(a1 + 4) = 4096;
  *(u32 *)(a1 + 8) = 4096;
  return 4096;
}

int  SetAnimationWithSequence(u32 *a1, int a2, int a3)
{
  a1[13] = a3;
  a1[14] = -1;
  target_020899a0(a1 + 15, 1);
  InitAnimationState(a1);
  return target_02089b04(a1, a2);
}

int  SetAnimationAndReset(unsigned int *a1, unsigned int a2)
{
  SetField1CAndUpdate(a1, a2);
  return ApplyCurrentAnimResult_((int)a1);
}

int  UpdateNodeIfChanged(unsigned int *a1, int a2)
{
  int result;

  result = NNS_G2dTickAnimCtrl(a1, a2);
  if ( result != 0 )
    return ApplyCurrentAnimResult_((int)a1);
  return result;
}

int  ResetNodeAndUpdate(unsigned int *a1)
{
  NNS_G2dResetAnimCtrlState(a1);
  a1[3] = 1;
  return ApplyCurrentAnimResult_((int)a1);
}

u32 * InitNodeWithParams(int a1, int a2, int a3)
{
  u32 *result;

  result = (u32 *)target_02089ec0(a1);
  result[9] = -1;
  result[10] = a2;
  result[11] = a3;
  return result;
}

int  ReadU16Advance(u32 *a1)
{
  int v1;

  v1 = *(unsigned short *)*a1;
  *a1 += 2;
  return v1;
}

int ProcessSoundUpdateLocked()
{
  int v0;
  int v1;

  while ( SND_RecvCommandReply(0) != 0 )
    ;
  v0 = NNSi_SndPlayerMain();
  v1 = NNSi_SndCaptureMain(v0);
  NNSi_SndArcStrmMain(v1);
  return SND_FlushCommand(0);
}

int ShutdownSoundSystem_0208bf78()
{
  int v0;
  int v1;
  int v2;

  NNS_SndPlayerStopSeqAll(0);
  v0 = NNS_SndArcStrmStopAll(0);
  NNSi_SndCaptureStop(v0);
  SendSoundCommand16(0);
  v1 = SND_StopTimer(0xffffu, 0xffffu, 0xffffu, 0);
  v2 = GetSoundStatusLocked(v1);
  SND_FlushCommand(1);
  return SND_WaitForCommandProc(v2);
}

int StopAllSoundsAndReset()
{
  int v0;
  int v1;

  NNSi_SndCaptureBeginSleep();
  v0 = SND_StopTimer(0, 0, 0, 0);
  v1 = GetSoundStatusLocked(v0);
  SND_FlushCommand(1);
  return SND_WaitForCommandProc(v1);
}

void NNS_SndHandleInit(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
}

int  NNSi_SndPlayerAllocHeap(int a1, int a2)
{
  unsigned short *v2;
  int v4;
  int v5;

  v2 = (unsigned short *)((char *)0x21d2da4u + 36 * a1);
  v4 = NNS_FndGetNextListObject(v2 + 6, 0);
  v5 = v4;
  if ( v4 == 0 )
    return 0;
  NNS_FndRemoveListObject((int)(v2 + 6), v4);
  *(u32 *)(v5 + 12) = a2;
  *(u32 *)(a2 + 8) = v5;
  NNS_SndHeapClear(*(u32 *)(v5 + 8));
  return *(u32 *)(v5 + 8);
}

int  InsertPrioList(int a1)
{
  int v2;
  unsigned short *v3;

  v2 = NNS_FndGetNextListObject((unsigned short *)0x21d2958u, 0);
  if ( v2 != 0 )
  {
    v3 = (unsigned short *)0x21d2958u;
    do
    {
      if ( *(unsigned char *)(a1 + 61) < (unsigned int)*(unsigned char *)(v2 + 61) )
        break;
      v2 = NNS_FndGetNextListObject(v3, v2);
    }
    while ( v2 != 0 );
  }
  return NNS_FndInsertListObject((int)0x21d2958u, v2, a1);
}

int  AllocSeqPlayer(int a1)
{
  int v2;
  int v3;

  v2 = NNS_FndGetNextListObject((unsigned short *)0x21d294cu, 0);
  if ( v2 == 0 )
  {
    v3 = NNS_FndGetNextListObject((unsigned short *)0x21d2958u, 0);
    v2 = v3;
    if ( a1 < *(unsigned char *)(v3 + 61) )
      return 0;
    ForceStopSeq(v3);
  }
  NNS_FndRemoveListObject((int)0x21d294cu, v2);
  *(u8 *)(v2 + 61) = a1;
  target_0208c8cc(v2);
  return v2;
}

unsigned int  ReleaseSoundTrack(int a1)
{
  unsigned int result;

  ClearLockBit(*(u32 *)(a1 + 64));
  NNS_FndRemoveListObject((int)0x21d3228u, a1);
  result = *(u32 *)(a1 + 36) & 0xFFFFFFFE;
  *(u32 *)(a1 + 36) = result;
  return result;
}

u32 ResetSoundGlobals(void)
{
    *(volatile u32 *)0x21d32f4u = 0u;
    *(volatile u32 *)(0x21d32f4u + 0x48u) = 0u;
    return 0x21d32f4u;
}

u32 GetGlobal021d38f0(void)
{
    u32 v0 = *(volatile u32 *)0x21d38f0u;
    return v0;
}

u32 SetChannelField14(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)0x21d38f0u;
    u32 v1 = *(volatile u32 *)(v0 + 0x84u);
    *(volatile u32 *)((v1 + (arg0 << 4)) + 0x14u) = arg1;
    return (v1 + (arg0 << 4));
}

u32 ClearField8C(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x8cu) = 0u;
    return 0u;
}

u32 ClearField84(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x84u) = 0u;
    return 0u;
}

u32 ClearField88(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg2 + 0x88u) = 0u;
    return 0u;
}

int  ReleaseHandle_0208dba4(unsigned int *a1)
{
  NNS_SndHeapClear(a1);
  return NNS_FndDestroyFrmHeap(*a1);
}

int  NNS_SndHeapSaveState(u32 **a1)
{
  if ( NNS_FndRecordStateForFrmHeap(*a1, *((unsigned short *)a1 + 6)) == 0 )
    return -1;
  if ( target_0208de44(a1) != 0 )
    return *((unsigned short *)a1 + 6) - 1;
  NNS_FndFreeByStateToFrmHeap(*a1, 0);
  return -1;
}

int  AllocAndAppendListNode(int *a1)
{
  unsigned int v2;
  int v3;

  v2 = NNS_FndAllocFromFrmHeapEx(*a1, 20, 4);
  v3 = v2;
  if ( v2 == 0 )
    return 0;
  CallWithZeroArg_0208de00(v2);
  target_020876d4((int)(a1 + 1), v3);
  return 1;
}
