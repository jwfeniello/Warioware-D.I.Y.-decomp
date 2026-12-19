/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleChannelStateEvent_02020048 main_02020048_usa_call
#define ReadChannelFlagOrFallback main_020208c8_usa_call
#define DoNothing_020208e8 main_020208e8_usa_call
#define DoNothing_020209fc main_020209fc_usa_call
#define ResetStateObject main_02020a00_usa_call
#define ResetWorkerSlotA main_02020a28_usa_call
#define DestroyAndFree_02020a54 main_02020a54_usa_call
#define ResetWorkerSlotField30 main_02020a70_usa_call
#define DestructBlockBase_02020a90 main_02020a90_usa_call
#define DestroyAndFree_02020aa4 main_02020aa4_usa_call
#define DestructBlockBase_02020ac0 main_02020ac0_usa_call
#define DestroyAndFree_02020ad4 main_02020ad4_usa_call
#define ResetWorkerSlotFields38To40 main_02020af0_usa_call
#define DestructBlockBase_02020b10 main_02020b10_usa_call
#define DestroyAndFree_02020b24 main_02020b24_usa_call
#define DestructBlockBase_02020b40 main_02020b40_usa_call
#define DestroyAndFree_02020b54 main_02020b54_usa_call
#define DestroyAndFree_02020b70 main_02020b70_usa_call
#define InitTransferOperation main_02020c78_usa
#define FreeWorkerPtrIfSet_0202193c main_0202193c_usa_call
#define FreeWorkerPtrIfSet_02021960 main_02021960_usa_call
#define FreeWorkerPtrIfSet_02021984 main_02021984_usa_call
#define FreeWorkerPtrIfSet_020219a8 main_020219a8_usa_call
#define AdvanceToConnectedState main_02021a78_usa_call
#define ChannelBaseDestructor_02018698 target_02018698
#define OperatorDelete_02002878 target_02002878
#define CallWorkerFreeCallback target_0202621c
#define ClearFields38To40 target_02018850
#define ClearField30Flags target_02018b8c
#define CompleteMpStep target_0201eef0
#define RaiseMpError target_0201ef74
#define FailMpStep target_0201ef1c
#define IsMpScanning target_0201ef4c
#define MpStepStartScan target_0201f840
#define AnswerTransferEvent target_02021ae8
#define PushTransferEvent target_02023d6c
#define SetTouchCallbackLocked target_0209e740
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int ChannelBaseDestructor_02018698();
extern int ClearFields38To40();
extern int ClearField30Flags();
extern int CompleteMpStep();
extern int FailMpStep();
extern int IsMpScanning();
extern int RaiseMpError();
extern int MpStepStartScan();
extern int AnswerTransferEvent();
extern int PushTransferEvent();
extern int CallWorkerFreeCallback();
extern int SetTouchCallbackLocked();

int  HandleChannelStateEvent_02020048(int a1, int a2)
{
  if ( *(u16 *)(a2 + 2) != 0 )
  {
    RaiseMpError(a1, 1);
    return FailMpStep(a1, 11);
  }
  else if ( (unsigned short)SetTouchCallbackLocked(0x201fc24u) != 0 )
  {
    CompleteMpStep(a1, 11);
    return RaiseMpError(a1, 1);
  }
  else
  {
    return CompleteMpStep(a1, 11);
  }
}

int  ReadChannelFlagOrFallback(int a1)
{
  int result;

  result = IsMpScanning(a1);
  if ( result == 0 )
    return MpStepStartScan(a1);
  return result;
}

void DoNothing_020208e8(void)
{
}

void DoNothing_020209fc(void)
{
}

int  ResetStateObject(int a1)
{
  ClearField30Flags(a1);
  *(u32 *)(a1 + 84) = 0;
  *(u32 *)(a1 + 8) = 0;
  return 0;
}

int  ResetWorkerSlotA(u32 *a1)
{
  ClearFields38To40(a1);
  a1[18] = 0;
  a1[19] = 0;
  a1[2] = 0;
  return 0;
}

u32 * DestroyAndFree_02020a54(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  ResetWorkerSlotField30(u32 *a1)
{
  ClearField30Flags((int)a1);
  a1[14] = 0;
  a1[15] = 0;
  a1[2] = 0;
  return 0;
}

u32 * DestructBlockBase_02020a90(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

u32 * DestroyAndFree_02020aa4(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

u32 * DestructBlockBase_02020ac0(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

u32 * DestroyAndFree_02020ad4(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

int  ResetWorkerSlotFields38To40(u32 *a1)
{
  ClearFields38To40(a1);
  a1[17] = 0;
  a1[18] = 0;
  a1[2] = 0;
  return 0;
}

u32 * DestructBlockBase_02020b10(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

u32 * DestroyAndFree_02020b24(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

u32 * DestructBlockBase_02020b40(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

u32 * DestroyAndFree_02020b54(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

u32 * DestroyAndFree_02020b70(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  OperatorDelete_02002878((int)a1);
  return a1;
}

void InitTransferOperation(u32 arg0)
{
    *(volatile u8 *)arg0 = 0u;
    *(volatile u8 *)(arg0 + 1u) = 0u;
    *(volatile u8 *)(arg0 + 2u) = 0u;
    *(volatile u8 *)(arg0 + 3u) = 0u;
    *(volatile u8 *)(arg0 + 4u) = 1u;
}

int  FreeWorkerPtrIfSet_0202193c(int result, int *a2)
{
  int v3;

  v3 = *a2;
  if ( v3 != 0 )
  {
    CallWorkerFreeCallback(result, v3);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  FreeWorkerPtrIfSet_02021960(int result, int *a2)
{
  int v3;

  v3 = *a2;
  if ( v3 != 0 )
  {
    CallWorkerFreeCallback(result, v3);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  FreeWorkerPtrIfSet_02021984(int result, int *a2)
{
  int v3;

  v3 = *a2;
  if ( v3 != 0 )
  {
    CallWorkerFreeCallback(result, v3);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  FreeWorkerPtrIfSet_020219a8(int result, int *a2)
{
  int v3;

  v3 = *a2;
  if ( v3 != 0 )
  {
    CallWorkerFreeCallback(result, v3);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  AdvanceToConnectedState(int result, int a2)
{
  int v2;

  v2 = result;
  if ( *(u32 *)(result + 3968) == 6 )
  {
    PushTransferEvent(result, 1, 10);
    *(u32 *)(v2 + 3968) = 7;
    if ( a2 == 0 )
      AnswerTransferEvent(v2, 1);
    *(u8 *)(v2 + 12565) = a2;
    return v2 + 12288;
  }
  return result;
}
