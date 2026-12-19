/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseLink ov005_021ff514_usa_call
#define StopLinkTransfers ov005_021ff8f0_usa_call
#define ClearLinkError ov005_021ff934_usa_call
#define ClearPartnerGoneError ov005_021ff968_usa_call
#define StopWatchingLink ov005_021fff00_usa_body
#define ClearWifiErrors ov005_022003f0_usa_call
#define IsWifiBusy ov005_022012ec_usa_call
#define HideFooterButtons ov005_0220193c_usa_call
#define SetSelectionMarkShape ov005_022025a8_usa_call
#define HideNote ov005_02202e40_usa_call
#define StopPackThread ov005_02203438_usa_call
#define PackCreation ov005_0220348c_usa_call
#define UnpackCreation ov005_022034c8_usa_call
#define CopyPackedCreation ov005_02203508_usa_call
#define DestructWifiUtility ov005_022036f0_usa_call
#define DeletingDestructWifiUtility ov005_0220370c_usa_call
#define DeletingDestructCenterContainer ov005_02203730_usa_call
#define SetSpriteAnimationIndex target_0200aa2c
#define StartPackThread target_02203284
#define DestructCompositeBase target_02002090
#define OperatorDelete_02002878 target_02002878
#define ClearMpError target_0201dc84
#define GetTransferContext_020263b8 target_020263b8
#define SeekKeyframeToEnd target_0200d3d8
#define SetControlVisibility target_0200ea20
#define DestructDisplayContainerBase target_02011b80
#define ReleaseChannelSlotByPointer target_02019b7c
#define CloseChannelSlotsForOwner target_02019e10
#define GetTransferChannelChecked target_0201d91c
#define RequestChannelDrain target_0201dbf8
#define GetTransferChannelMode target_0201dc78
#define Transfer_Call02021ac4 target_02026534
#define Transfer_HasPendingNetworkFlags target_02026704
#define Transfer_GetByte31E7 target_02026714
#define SetTransferFlag314B target_02026724
#define Transfer_HasPendingConnectionWork target_020267e0
#define Transfer_GetByte31F7 target_020267f0
#define SetTransferFlag317E target_02026800
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define CanRunStep target_021fc1d8
#define ResetLinkHandles target_021fd420
#define SetFooterButton target_0220185c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int DestructCompositeBase();
extern int OperatorDelete_02002878();
extern int SetSpriteAnimationIndex();
extern int SeekKeyframeToEnd();
extern int SetControlVisibility();
extern int DestructDisplayContainerBase();
extern int ReleaseChannelSlotByPointer();
extern int CloseChannelSlotsForOwner();
extern int GetTransferChannelChecked();
extern int RequestChannelDrain();
extern int GetTransferChannelMode();
extern int ClearMpError();
extern int GetTransferContext_020263b8();
extern int Transfer_Call02021ac4();
extern int Transfer_HasPendingNetworkFlags();
extern int Transfer_GetByte31E7();
extern int SetTransferFlag314B();
extern int Transfer_HasPendingConnectionWork();
extern int Transfer_GetByte31F7();
extern int SetTransferFlag317E();
extern int WakeThreadIfNotDone();
extern int OS_IsThreadTerminated();
extern int WakeThreadLocked();
extern int CanRunStep();
extern int ResetLinkHandles();
extern int target_021ff934();
extern int target_021fff00();
extern int SetFooterButton();
extern int StartPackThread();
extern int target_02203438();

int  CloseLink(int a1, int a2)
{
  int result;

  ResetLinkHandles(*(u32 *)(a1 + 167548));
  RequestChannelDrain(*(u32 *)0x21a2b34u);
  **(u8 **)(a1 + 167548) = 0;
  result = target_021ff934(a1);
  if ( a2 == 0 )
    return target_021fff00(a1);
  return result;
}

int  StopLinkTransfers(int a1)
{
  int v2;

  v2 = GetTransferChannelChecked(*(u32 *)0x21a2b34u);
  ReleaseChannelSlotByPointer(v2, *(u32 *)(a1 + 167548) + 12);
  return CloseChannelSlotsForOwner(v2, *(u32 *)(a1 + 167548) + 88);
}

int  ClearLinkError(int a1)
{
  int result;

  ClearMpError(*(u32 *)0x21a2b34u, 0);
  *(u8 *)(a1 + 167564) = 0;
  result = *(u32 *)(a1 + 167548);
  *(u8 *)(result + 1) = 0;
  return result;
}

int ClearPartnerGoneError()
{
  int v0;
  int result;

  v0 = *(u32 *)0x21a2b34u;
  result = GetTransferChannelMode(*(u32 *)0x21a2b34u);
  if ( result == 4 )
    return ClearMpError(v0, 0);
  return result;
}

u32 StopWatchingLink(u32 arg0)
{
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe81u) = 0u;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe82u) = 0u;
    u32 v2 = *(volatile u32 *)0x20bfc00u;
    u32 v3 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x28000u) + 0xe84u) = v2;
    *(volatile u32 *)((arg0 + 0x28000u) + 0xe88u) = v3;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe8cu) = 0u;
    *(volatile u8 *)((arg0 + 0x28000u) + 0xe8du) = 0u;
    return (arg0 + 0x28000u);
}

int ClearWifiErrors()
{
  int v0;
  int result;

  v0 = GetTransferContext_020263b8();
  Transfer_Call02021ac4();
  if ( Transfer_GetByte31F7(v0) != 0 )
    SetTransferFlag317E(v0);
  if ( Transfer_GetByte31E7(v0) != 0 )
    SetTransferFlag314B(v0);
  result = *(u32 *)0x21a2b90u;
  **(u8 **)0x21a2b90u = 0;
  return result;
}

int  IsWifiBusy(int a1)
{
  int v2;

  if ( !CanRunStep(a1) )
    return 1;
  v2 = GetTransferContext_020263b8();
  if ( Transfer_HasPendingConnectionWork() != 0 )
    return 1;
  else
    return Transfer_HasPendingNetworkFlags(v2);
}

int  HideFooterButtons(int a1)
{
  int i;
  int result;

  for ( i = 0; i < 23; ++i )
    result = SetFooterButton(a1, i, 0, 1);
  return result;
}

int  SetSelectionMarkShape(int a1, int a2)
{
  int v3;

  v3 = 0;
  switch ( a2 )
  {
    case 0:
      v3 = 79;
      break;
    case 1:
      v3 = 111;
      break;
    case 2:
      v3 = 81;
      break;
    case 3:
      v3 = 80;
      break;
    case 4:
      v3 = 136;
      break;
    case 5:
      v3 = 167;
      break;
    case 6:
      v3 = 83;
      break;
    case 7:
      v3 = 84;
      break;
    case 8:
      v3 = 91;
      break;
    case 9:
      v3 = 76;
      break;
    case 10:
      v3 = 77;
      break;
    case 11:
      v3 = 92;
      break;
    case 12:
      v3 = 90;
      break;
    default:
      break;
  }
  if ( a2 >= 11 && a2 < 13 )
    return SetSpriteAnimationIndex(a1 + 164824, v3);
  if ( a2 >= 8 && a2 < 11 )
    return SetSpriteAnimationIndex(a1 + 164456, v3);
  SetSpriteAnimationIndex(a1 + 163720, v3);
  return SetSpriteAnimationIndex(a1 + 164088, v3);
}

int  HideNote(int a1)
{
  *(u8 *)(a1 + 14144) &= ~1u;
  SeekKeyframeToEnd(a1 + 14136);
  return SetControlVisibility(a1 + 14100, 0);
}

int  StopPackThread(int a1)
{
  int result;

  result = *(unsigned char *)(a1 + 309884);
  if ( result != 0 )
  {
    if ( OS_IsThreadTerminated(a1 + 307644) == 0 )
    {
      WakeThreadLocked(a1 + 307644);
      WakeThreadIfNotDone(a1 + 307644);
    }
    *(u8 *)(a1 + 309884) = 0;
    return a1 + 307200;
  }
  return result;
}

int  PackCreation(u32 *a1, int a2, int a3)
{
  target_02203438((int)a1);
  a1[76906] = a2;
  a1[76907] = a3;
  a1[76908] = 0;
  a1[76909] = 0;
  a1[76910] = 0;
  return StartPackThread((int)a1);
}

int  UnpackCreation(u32 *a1, int a2, int a3, int a4)
{
  target_02203438((int)a1);
  a1[76906] = 0;
  a1[76907] = 0;
  a1[76908] = a4;
  a1[76909] = a2;
  a1[76910] = a3;
  return StartPackThread((int)a1);
}

int  CopyPackedCreation(u32 *a1, int a2, int a3, int a4)
{
  target_02203438((int)a1);
  a1[76906] = 0;
  a1[76907] = a3;
  a1[76908] = a4;
  a1[76909] = a2;
  a1[76910] = a3;
  return StartPackThread((int)a1);
}

int  DestructWifiUtility(int a1)
{
  DestructCompositeBase(a1, (int *)0x2206450u);
  return a1;
}

int  DeletingDestructWifiUtility(int a1)
{
  DestructCompositeBase(a1, (int *)0x2206450u);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DeletingDestructCenterContainer(int a1)
{
  DestructDisplayContainerBase();
  OperatorDelete_02002878(a1);
  return a1;
}
