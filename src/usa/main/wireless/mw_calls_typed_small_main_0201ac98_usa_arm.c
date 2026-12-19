/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearChannelRequest main_0201ac98_usa
#define ClearChannelEntryStruct main_0201aed4_usa
#define GetChannelEntryForType main_0201b4fc_usa_body
#define ClearChannelRecord main_0201b554_usa
#define SetRecordAndSize main_0201b79c_usa_call
#define FindChannelSlotById main_0201bf60_usa_call
#define NextSequenceNumber main_0201c338_usa_body
#define ClearChannelEntry main_0201c3ac_usa
#define GetPacketNibble main_0201d380_usa_call
#define ConstructMpMgr main_0201d5a0_usa_call
#define AlignBufferPointer32 main_0201d67c_usa
#define DoNothing_0201d68c main_0201d68c_usa_call
#define DoNothing_0201d6b0 main_0201d6b0_usa_call
#define GetOrCreateChannelManager main_0201d754_usa_call
#define InitDefaultChannelConfig main_0201d7d0_usa_call
#define StoreWordPairAt4 main_0201d94c_usa_body
#define GetTransferStateByte main_0201dc54_usa_body
#define GetTransferChannelMode main_0201dc78_usa_body
#define CountActiveChannelsFrom1 main_0201ddec_usa_call
#define SetTransferChoiceFlags main_0201de60_usa_body
#define ResetTransferFlags main_0201de74_usa_body
#define GetChannelCurrentState main_0201e16c_usa_call
#define GetChannelCurrentIndex main_0201e18c_usa_call
#define GetActiveChannelMask_0201e1ac main_0201e1ac_usa_call
#define GetChannelSlotState target_0201f214
#define IsChannelRegistered target_02019c30
#define OperatorNew target_02002840
#define ByteSwap16 target_02019234
#define ConstructMpSRMgr target_02019744
#define GetEncodedRecordSize target_0201bebc
#define ConstructMpScanBuffers target_0201d690
#define SetMpSRMgr target_0201d8cc
#define ResetMpStateMachine target_0201e908
#define ClearMpConnections target_0201e980
#define ResetChannelPacketState target_0201e9c0
#define ResetChannelFlags target_0201ea30
#define GetMpConfig target_0201eb90
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorNew();
extern int ByteSwap16();
extern int ConstructMpSRMgr();
extern int IsChannelRegistered();
extern int GetEncodedRecordSize();
extern int target_0201d5a0();
extern int target_0201d67c();
extern int ConstructMpScanBuffers();
extern int target_0201d7d0();
extern int SetMpSRMgr();
extern int target_0201e16c();
extern int target_0201e18c();
extern int ResetMpStateMachine();
extern int ClearMpConnections();
extern int ResetChannelPacketState();
extern int ResetChannelFlags();
extern int GetMpConfig();
extern int GetChannelSlotState();

u32 ClearChannelRequest(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = 0u;
    *(volatile u16 *)(arg1 + 2u) = 0u;
    *(volatile u8 *)(arg1 + 8u) = 0u;
    *(volatile u8 *)(arg1 + 9u) = 0u;
    return 0u;
}

u32 ClearChannelEntryStruct(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg1 = 0u;
    *(volatile u8 *)(arg1 + 4u) = 0u;
    *(volatile u8 *)(arg1 + 5u) = 0u;
    *(volatile u8 *)(arg1 + 6u) = 0u;
    *(volatile u8 *)(arg1 + 7u) = 0u;
    *(volatile u32 *)(arg1 + 8u) = 0u;
    return 0u;
}

int  GetChannelEntryForType(int a1, int a2)
{
  if ( a2 == 13 )
    return a1 + 2292;
  if ( a2 == 14 )
    return a1 + 2372;
  return 0;
}

u32 ClearChannelRecord(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = 0u;
    *(volatile u8 *)(arg1 + 0x10u) = 0u;
    *(volatile u16 *)(arg1 + 0x12u) = 0u;
    *(volatile u16 *)(arg1 + 0x14u) = 0u;
    return 0u;
}

int  SetRecordAndSize(u32 *a1, int a2)
{
  int result;

  a1[18] = a2;
  if ( a2 != 0 )
    result = GetEncodedRecordSize(a1[17], a2);
  else
    result = 0;
  a1[2] = result;
  return result;
}

int  FindChannelSlotById(int a1, int a2)
{
  if ( IsChannelRegistered(a1, a1 + 2292) != 0 && *(u32 *)(a1 + 2364) == a2 )
    return a1 + 2292;
  if ( IsChannelRegistered(a1, a1 + 2372) != 0 && *(u32 *)(a1 + 2444) == a2 )
    return a1 + 2372;
  return 0;
}

int  NextSequenceNumber(int a1, int *a2)
{
  int result;

  if ( *a2 == 255 )
    result = 1;
  else
    result = *a2 + 1;
  *a2 = result;
  return result;
}

u32 ClearChannelEntry(u32 arg0, u32 arg1)
{
    *(volatile u32 *)arg1 = 0u;
    *(volatile u32 *)(arg1 + 4u) = 0u;
    *(volatile u32 *)(arg1 + 8u) = 0u;
    *(volatile u8 *)(arg1 + 0xcu) = 0u;
    *(volatile u8 *)(arg1 + 0xdu) = 0u;
    return 0u;
}

int  GetPacketNibble(unsigned short *a1, int a2)
{
  int v2;

  v2 = *a1;
  if ( a2 != 0 )
    v2 = ByteSwap16(v2);
  return (v2 >> 4) & 0xF;
}

int  ConstructMpMgr(int a1)
{
  *(u32 *)a1 = 0x20c09d8u;
  *(u32 *)(a1 + 4) = 0;
  *(u32 *)(a1 + 8) = 0;
  ConstructMpSRMgr(a1 + 56);
  target_0201d67c(a1 + 6652);
  ConstructMpScanBuffers(a1 + 6992);
  *(u32 *)(a1 + 12) = 0;
  *(u32 *)(a1 + 16) = 0;
  *(u32 *)(a1 + 20) = 0;
  *(u32 *)(a1 + 24) = 0;
  *(u32 *)(a1 + 28) = 0;
  target_0201d7d0(a1);
  SetMpSRMgr(a1, a1 + 56);
  *(u32 *)(a1 + 5972) = 0;
  ResetMpStateMachine(a1);
  *(u32 *)(a1 + 9160) = 0;
  *(u32 *)(a1 + 9164) = 0;
  *(u8 *)(a1 + 9168) = 0;
  *(u8 *)(a1 + 9169) = 0;
  *(u8 *)(a1 + 9170) = 0;
  *(u8 *)(a1 + 9171) = 0;
  *(u8 *)(a1 + 6088) = -1;
  *(u8 *)(a1 + 6089) = -1;
  ClearMpConnections(a1);
  ResetChannelPacketState(a1);
  *(u8 *)(a1 + 6752) = 0;
  ResetChannelFlags(a1);
  return a1;
}

void AlignBufferPointer32(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x60u) = ((arg0 + 0x1fu) & ~0x1fu);
}

void DoNothing_0201d68c(void)
{
}

void DoNothing_0201d6b0(void)
{
}

int GetOrCreateChannelManager()
{
  int v0;

  if ( *(u32 *)0x21a2b34u == 0 )
  {
    v0 = OperatorNew(0x23d4u);
    if ( v0 != 0 )
      v0 = target_0201d5a0(v0);
    *(u32 *)0x21a2b34u = v0;
  }
  return *(u32 *)0x21a2b34u;
}

int InitDefaultChannelConfig()
{
  int result;

  result = GetMpConfig();
  *(u32 *)result = 0x3fff23u;
  *(u8 *)(result + 4) = 15;
  *(u8 *)(result + 5) = 4;
  *(u16 *)(result + 6) = 900;
  *(u32 *)(result + 8) = 0;
  *(u32 *)(result + 12) = 4;
  *(u32 *)(result + 16) = 4;
  *(u8 *)(result + 20) = 1;
  *(u8 *)(result + 21) = 3;
  return result;
}

int  StoreWordPairAt4(int result, int a2, int a3)
{
  *(u32 *)(result + 4) = a2;
  *(u32 *)(result + 8) = a3;
  return result;
}

int  GetTransferStateByte(int a1)
{
  return *(unsigned char *)(a1 + 9151);
}

int  GetTransferChannelMode(int a1)
{
  return *(u32 *)(a1 + 9164);
}

int  CountActiveChannelsFrom1(int a1)
{
  int v2;
  unsigned int i;
  int v4;

  v2 = 0;
  for ( i = 1; i < 0x10; ++i )
  {
    v4 = GetChannelSlotState(a1, i);
    if ( v4 != 0 )
      ++v2;
  }
  return v2;
}

int  SetTransferChoiceFlags(int a1)
{
  int result;

  result = a1 + 4096;
  *(u8 *)(result + 2657) = 1;
  *(u8 *)(result + 2658) = 1;
  return result;
}

int  ResetTransferFlags(int a1)
{
  int result;

  result = a1 + 4096;
  *(u8 *)(result + 2657) = 0;
  *(u8 *)(result + 2658) = 1;
  return result;
}

int  GetChannelCurrentState(int a1)
{
  int v1;

  v1 = *(unsigned char *)(a1 + 6088);
  if ( v1 == 255 )
    return 0;
  else
    return GetChannelSlotState(a1, v1);
}

int  GetChannelCurrentIndex(int a1)
{
  if ( target_0201e16c(a1) != 0 )
    return *(unsigned char *)(a1 + 6088);
  else
    return 255;
}

int  GetActiveChannelMask_0201e1ac(int a1, int a2)
{
  int v2;
  unsigned int i;

  v2 = 0;
  for ( i = 0; i < 0x10; ++i )
  {
    if ( (a2 != 0 || i != target_0201e18c(a1)) && GetChannelSlotState(a1, i) != 0 )
      v2 |= 1 << i;
  }
  return v2;
}
