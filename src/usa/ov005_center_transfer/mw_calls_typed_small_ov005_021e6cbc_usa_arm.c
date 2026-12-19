/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WithdrawSentCommand ov005_021e6cbc_usa_call
#define FinishDeliveryProgress ov005_021e6ec4_usa_body
#define DoNothing_021e770c ov005_021e770c_usa_call
#define WaitForRefusalSent ov005_021e7a28_usa_call
#define DoNothing_021e7e9c ov005_021e7e9c_usa_call
#define KeepStocking ov005_021e8100_usa_call
#define StopListeningForCommand ov005_021e9df4_usa_call
#define ListenForCommand ov005_021e9e20_usa_call
#define WaitForWiiCatalog ov005_021ea0e8_usa_call
#define EnableInterrupts_021ea1ec ov005_021ea1ec_usa_call
#define UnlockWfcMenu ov005_021ea7c8_usa_call
#define ClearStoreStep ov005_021eb4d4_usa_body
#define UnlockWfcMenuB ov005_021eb73c_usa_call
#define ResetMpHandle target_020186dc
#define GetTransferChannelChecked target_0201d91c
#define AssertMpHandleBusy target_02018744
#define SetSignalShown target_02201bec
#define GetMessageString target_0200c3cc
#define SetChannelItemParams target_02018c48
#define ReleaseChannelSlotByPointer target_02019b7c
#define RegisterPendingChannelItem target_02019c64
#define CloseChannelSlotsForOwner target_02019e10
#define FadeBackToShelf target_021e7a48
#define FinishWiiShipping target_021ea128
#define ShowHint target_021fc71c
#define AreHandlesDoneB target_021ffa80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int GetMessageString();
extern int ResetMpHandle();
extern int AssertMpHandleBusy();
extern int SetChannelItemParams();
extern int ReleaseChannelSlotByPointer();
extern int RegisterPendingChannelItem();
extern int CloseChannelSlotsForOwner();
extern int GetTransferChannelChecked();
extern int FadeBackToShelf();
extern int FinishWiiShipping();
extern int ShowHint();
extern int AreHandlesDoneB();
extern int SetSignalShown();

int  WithdrawSentCommand(int a1)
{
  int v2;

  v2 = GetTransferChannelChecked(*(u32 *)0x21a2b34u);
  ReleaseChannelSlotByPointer(v2, a1 + 152);
  return ResetMpHandle(a1 + 152);
}

int  FinishDeliveryProgress(int a1)
{
  int result;

  result = a1 + 0x2000;
  *(u32 *)(result + 1560) = *(u32 *)(result + 1556);
  *(u8 *)(result + 1567) = 1;
  return result;
}

void DoNothing_021e770c(void)
{
}

int  WaitForRefusalSent(int result)
{
  if ( *(u32 *)(*(u32 *)(result + 167548) + 156) == 3 )
    return FadeBackToShelf();
  return result;
}

void DoNothing_021e7e9c(void)
{
}

int  KeepStocking(int a1)
{
  int v2;

  v2 = GetMessageString(0x21a2760u, 0x7001fu);
  return ShowHint(a1, v2, 0);
}

int  StopListeningForCommand(int a1)
{
  int v2;

  v2 = GetTransferChannelChecked(*(u32 *)0x21a2b34u);
  CloseChannelSlotsForOwner(v2, a1 + 228);
  return ResetMpHandle(a1 + 228);
}

int  ListenForCommand(int a1)
{
  int v2;
  int v3;
  int v4;

  v2 = *(u32 *)0x21a2b34u;
  v3 = GetTransferChannelChecked(*(u32 *)0x21a2b34u);
  ResetMpHandle(a1 + 228);
  AssertMpHandleBusy(a1 + 228, 0);
  *(u32 *)(a1 + 268) = 12;
  v4 = *(unsigned char *)(v2 + 9155);
  AssertMpHandleBusy(a1 + 228, 0);
  *(u32 *)(a1 + 272) = v4;
  SetChannelItemParams(a1 + 228, a1 + 293, 1);
  return RegisterPendingChannelItem(v3, a1 + 228);
}

int  WaitForWiiCatalog(int a1)
{
  int result;

  *(u32 *)(a1 + 9752) = *(u32 *)(*(u32 *)(a1 + 167548) + 100);
  result = AreHandlesDoneB(a1, 0, 1, 0);
  if ( result != 0 )
    return FinishWiiShipping(a1);
  return result;
}

u32 EnableInterrupts_021ea1ec(void)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 1u;
    return v0;
}

int  UnlockWfcMenu(int a1)
{
  SetSignalShown(a1, 0, 0);
  *(u8 *)(a1 + 9804) &= ~0x80u;
  return a1 + 0x2000;
}

u32 ClearStoreStep(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20bfc00u;
    u32 v1 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

int  UnlockWfcMenuB(int a1)
{
  SetSignalShown(a1, 0, 0);
  *(u8 *)(a1 + 9804) &= ~0x80u;
  return a1 + 0x2000;
}
