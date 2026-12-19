/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDefaultStateHandler_021ee618 ov005_021ee618_usa_call
#define SetDefaultStateHandler_021ef41c ov005_021ef41c_usa_call
#define ProcessLastTransferEntry ov005_021efc68_usa_call
#define GetChallengeText ov005_021f0910_usa_call
#define LoadTransferColumnTiles ov005_021f0bf0_usa_call
#define GetSelectedTransferRecordName ov005_021f5d9c_usa_call
#define SetDefaultStateHandler_021f686c ov005_021f686c_usa_call
#define SelectTransferSlotAndRefresh ov005_021f7ea8_usa_call
#define ClampS16_021fb690 ov005_021fb690_usa_body
#define ShowBoardLists ov005_021fb894_usa_call
#define DoNothing_021fc8e8 ov005_021fc8e8_usa_call
#define SetWindowBoxPosition ov005_021fcbcc_usa_body
#define RememberShelfSelection ov005_021fce5c_usa_body
#define OnShelfLoaded ov005_021fd1a0_usa_call
#define DoNothing_021fd1dc ov005_021fd1dc_usa_call
#define ResetLinkHandles ov005_021fd420_usa_call
#define SetControlVisibility target_0200ea20
#define ResetMpHandle target_020186dc
#define CopyToVram target_020086d8
#define ReleaseChannelSlotByPointer target_02019b7c
#define CloseChannelSlotsForOwner target_02019e10
#define GetTransferChannelChecked target_0201d91c
#define WithdrawSentCommand target_021e6cbc
#define StopListeningForCommand target_021e9df4
#define GetBigNameTiles target_021f0a90
#define GetStoreThemeNumber target_021f0d7c
#define GetStoreCellGame target_021f5b68
#define GetStoreGameHeader target_021f5bb4
#define ShowFriendButtons target_021f8304
#define UpdateShelfButtons target_021fcf48
#define SelectFriendPage target_021ff318
#define IsTouchScreenDark target_022028e4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int CopyToVram();
extern int SetControlVisibility();
extern int ResetMpHandle();
extern int ReleaseChannelSlotByPointer();
extern int CloseChannelSlotsForOwner();
extern int GetTransferChannelChecked();
extern int WithdrawSentCommand();
extern int StopListeningForCommand();
extern int GetBigNameTiles();
extern int GetStoreThemeNumber();
extern int GetStoreCellGame();
extern int GetStoreGameHeader();
extern int ShowFriendButtons();
extern int UpdateShelfButtons();
extern int SelectFriendPage();
extern int IsTouchScreenDark();

u32 SetDefaultStateHandler_021ee618(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20bfc00u;
    u32 v1 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

u32 SetDefaultStateHandler_021ef41c(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20bfc00u;
    u32 v1 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

int  ProcessLastTransferEntry(int a1)
{
  int v1;

  v1 = *(u32 *)(*(u32 *)0x21a2b90u + 5944);
  if ( v1 > 0 )
    return GetStoreThemeNumber(a1, v1 - 1);
  else
    return 0;
}

int GetChallengeText()
{
  if ( *(u32 *)(*(u32 *)0x21a2b90u + 7108) != 0 )
    return *(u32 *)0x21a2b90u + 7288;
  else
    return 0;
}

int  LoadTransferColumnTiles(int result)
{
  int v1;

  if ( *(u32 *)(*(u32 *)0x21a2b90u + 5760) != 0 )
  {
    v1 = GetBigNameTiles(result, 0);
    return CopyToVram(24, v1, 58624, 640 * *(u32 *)(*(u32 *)0x21a2b90u + 5760));
  }
  return result;
}

int  GetSelectedTransferRecordName(int a1)
{
  int v2;
  int v4;
  int v5;

  v2 = *(u32 *)(*(u32 *)0x21a2b90u + 3972);
  if ( v2 < 0 )
    return 0;
  v4 = GetStoreCellGame(a1, v2);
  v5 = GetStoreGameHeader(a1, v4);
  *(u8 *)(v5 + 52) = 0;
  return v5 + 28;
}

u32 SetDefaultStateHandler_021f686c(u32 arg0)
{
    u32 v0 = *(volatile u32 *)0x20bfc00u;
    u32 v1 = *(volatile u32 *)(0x20bfc00u + 4u);
    *(volatile u32 *)((arg0 + 0x2000u) + 0x588u) = v0;
    *(volatile u32 *)((arg0 + 0x2000u) + 0x58cu) = v1;
    return (arg0 + 0x2000u);
}

int  SelectTransferSlotAndRefresh(int a1, int a2)
{
  int result;

  result = SelectFriendPage(a1, a2, 1);
  if ( result != 0 )
    return ShowFriendButtons(a1);
  return result;
}

short * ClampS16_021fb690(short *result, int a2, int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}

int  ShowBoardLists(int a1, int a2)
{
  SetControlVisibility(a1 + 27628);
  SetControlVisibility(a1 + 27844, a2);
  return SetControlVisibility(a1 + 28060, a2);
}

void DoNothing_021fc8e8(void)
{
}

u32 SetWindowBoxPosition(u32 arg0, u32 arg1)
{
    *(volatile u16 *)(arg1 + 0x14u) = 0x80u;
    u32 v1 = *(volatile u16 *)((arg0 + 0x100u) + 0x36u);
    *(volatile u16 *)(arg1 + 0x16u) = (((s32)((v1 << 3) + ((v1 << 3) >> 31)) >> 1) + 0x4au);
    return (((s32)((v1 << 3) + ((v1 << 3) >> 31)) >> 1) + 0x4au);
}

int  RememberShelfSelection(u32 *a1)
{
  u32 *v1;
  int result;

  v1 = a1 + 2048;
  a1[2420] = a1[2419];
  result = a1[35553];
  v1[373] = result;
  return result;
}

int  OnShelfLoaded(int a1)
{
  int v2;

  *(u8 *)(a1 + 9553) = 1;
  v2 = IsTouchScreenDark(a1);
  UpdateShelfButtons(a1, v2, 1);
  *(u8 *)(a1 + 18980) &= ~0x80u;
  return a1 + 0x4000;
}

void DoNothing_021fd1dc(void)
{
}

int  ResetLinkHandles(int a1)
{
  int v2;

  v2 = GetTransferChannelChecked(*(u32 *)0x21a2b34u);
  WithdrawSentCommand(a1);
  StopListeningForCommand(a1);
  ReleaseChannelSlotByPointer(v2, a1 + 12);
  ResetMpHandle(a1 + 12);
  CloseChannelSlotsForOwner(v2, a1 + 88);
  return ResetMpHandle(a1 + 88);
}
