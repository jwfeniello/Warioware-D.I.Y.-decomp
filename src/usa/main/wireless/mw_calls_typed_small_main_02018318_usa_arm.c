/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitMicSampler main_02018318_usa_call
#define OpenFileOrPanic main_02018384_usa_call
#define DestructChannelContainer main_020184c0_usa_call
#define ClearFields20And24 main_020184e8_usa
#define ConstructWaveChannel main_020184f8_usa_call
#define DestructMicInput main_02018530_usa_call
#define ConstructMpSRHandle main_020185d8_usa_body
#define DoNothing_02018740 main_02018740_usa_call
#define ConstructMpSendHandle main_0201880c_usa_call
#define ClearFields38To40 main_02018850_usa
#define GetMpHandlePacketNumber main_02018a0c_usa_body
#define ConstructMpRecvHandle main_02018b58_usa_call
#define ClearField30Flags main_02018b8c_usa
#define ByteSwap16 main_02019234_usa_body
#define ConstructMpSysSendHandle main_020196e4_usa_call
#define ConstructMpSysRecvHandle main_02019710_usa_call
#define DestructBlockBase_02019864 main_02019864_usa_call
#define DestructBlockBase_02019878 main_02019878_usa_call
#define GetMpPeerValue main_0201a64c_usa_body
#define StoreSwappedHalfword main_0201a73c_usa_call
#define ClearFields0CTo14 main_0201a85c_usa
#define FreeChannelPtrIfSet_0201a9a0 main_0201a9a0_usa_call
#define FreeChannelPtrIfSet_0201a9c4 main_0201a9c4_usa_call
#define GetPoolElement main_0201aa14_usa_body
#define ReturnZero_02093934 target_02093934
#define PM_SetAmp target_0209bc20
#define StopSoundStreamIfActive target_020183dc
#define ChannelBaseDestructor_02018698 target_02018698
#define CallChannelFreeCallback target_0201e2ac
#define ConstructMic target_020176e8
#define InitMicSampling target_02017760
#define FreeSampleBuffer target_02017828
#define InitPitchDetector target_02017ab4
#define ResetNoteTracker target_02017e5c
#define MIC_Init target_0209b074
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ConstructMic();
extern int InitMicSampling();
extern int FreeSampleBuffer();
extern int InitPitchDetector();
extern int ResetNoteTracker();
extern int StopSoundStreamIfActive();
extern int target_020184c0();
extern int target_020184e8();
extern int target_020185d8();
extern int ChannelBaseDestructor_02018698();
extern int target_0201880c();
extern int target_02018850();
extern int target_02018b58();
extern int target_02018b8c();
extern int target_02019234();
extern int CallChannelFreeCallback();
extern int ReturnZero_02093934();
extern int MIC_Init();
extern int PM_SetAmp();

u32 * InitMicSampler(u32 *a1)
{
  int v2;
  int v3;

  v2 = StopSoundStreamIfActive();
  v3 = ReturnZero_02093934(v2);
  if ( v3 == 0 )
    v3 = PM_SetAmp(0);
  if ( ReturnZero_02093934(v3) == 0 )
  {
    MIC_Init();
    PM_SetAmp(1);
  }
  InitMicSampling(a1, 4000, 64, 3, 2);
  a1[1036] = 0;
  return a1 + 1024;
}

int OpenFileOrPanic()
{
  int v0;
  int result;

  v0 = StopSoundStreamIfActive();
  result = ReturnZero_02093934(v0);
  if ( result == 0 )
    return PM_SetAmp(0);
  return result;
}

int  DestructChannelContainer(int a1)
{
  target_020184e8(a1 + 12);
  target_020184e8(a1 + 52);
  ResetNoteTracker(a1);
  return a1;
}

void ClearFields20And24(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
    *(volatile u32 *)(arg0 + 0x20u) = 0u;
}

int  ConstructWaveChannel(int a1)
{
  ConstructMic(a1);
  InitPitchDetector((u32 *)(a1 + 48));
  target_020184c0(a1 + 4052);
  *(u8 *)(a1 + 4148) &= ~1u;
  return a1;
}

u32 * DestructMicInput(u32 *a1)
{
  int v2;

  v2 = StopSoundStreamIfActive((int)a1);
  if ( ReturnZero_02093934(v2) == 0 )
    PM_SetAmp(0);
  *a1 = 0x20c0904u;
  FreeSampleBuffer((int)a1);
  return a1;
}

void ConstructMpSRHandle(u32 arg0)
{
    *(volatile u32 *)arg0 = 0x20c0a28u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u8 *)(arg0 + 0x20u) = 0u;
    *(volatile u8 *)(arg0 + 0x21u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
    *(volatile u32 *)(arg0 + 0x24u) = 0u;
}

void DoNothing_02018740(void)
{
}

u32 * ConstructMpSendHandle(u32 *a1)
{
  target_020185d8((int)a1);
  *a1 = 0x20c0b0cu;
  a1[10] = 0;
  a1[11] = 0;
  a1[12] = 1;
  a1[13] = 0xFFFF;
  target_02018850(a1);
  return a1;
}

void ClearFields38To40(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x38u) = 0u;
    *(volatile u32 *)(arg0 + 0x3cu) = 0u;
    *(volatile u32 *)(arg0 + 0x40u) = 0u;
}

int  GetMpHandlePacketNumber(u32 *a1)
{
  return a1[5] + a1[7] * a1[6];
}

u32 * ConstructMpRecvHandle(u32 *a1)
{
  target_020185d8((int)a1);
  *a1 = 0x20c0ab0u;
  a1[10] = 0;
  a1[11] = 0;
  target_02018b8c(a1);
  return a1;
}

void ClearField30Flags(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0x30u) = 0u;
    *(volatile u8 *)(arg0 + 0x34u) = 0u;
    *(volatile u8 *)(arg0 + 0x35u) = 0u;
}

u32 ByteSwap16(u32 arg0)
{
    return ((((((s32)arg0 >> 8) & 0xffu) | ((arg0 << 8) & 0xff00u)) << 16) >> 16);
}

u32 * ConstructMpSysSendHandle(u32 *a1)
{
  target_0201880c(a1);
  *a1 = 0x20c0aecu;
  a1[18] = 0;
  a1[19] = 0;
  return a1;
}

u32 * ConstructMpSysRecvHandle(u32 *a1)
{
  target_02018b58(a1);
  *a1 = 0x20c0a40u;
  a1[14] = 0;
  a1[21] = 0;
  a1[22] = -1;
  return a1;
}

u32 * DestructBlockBase_02019864(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

u32 * DestructBlockBase_02019878(u32 *a1)
{
  ChannelBaseDestructor_02018698(a1);
  return a1;
}

int  GetMpPeerValue(int a1, unsigned int a2)
{
  int v2;

  if ( a2 < 0x10 && *(u8 *)((v2 = a1 + 12 * a2) + 5408) != 0 )
    return *(unsigned short *)(v2 + 5410);
  else
    return 0;
}

int  StoreSwappedHalfword(unsigned short *a1, int a2, int a3)
{
  int result;

  result = *a1;
  if ( a3 != 0 )
    result = target_02019234(result);
  *(u16 *)(a2 + 2) = result;
  return result;
}

void ClearFields0CTo14(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = 0u;
    *(volatile u32 *)(arg0 + 0x14u) = 0u;
}

int  FreeChannelPtrIfSet_0201a9a0(int result, u32 *a2)
{
  if ( *a2 != 0 )
  {
    CallChannelFreeCallback(result);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  FreeChannelPtrIfSet_0201a9c4(int result, u32 *a2)
{
  if ( *a2 != 0 )
  {
    CallChannelFreeCallback(result);
    *a2 = 0;
    return 0;
  }
  return result;
}

int  GetPoolElement(u32 *a1, unsigned int a2)
{
  int v2;

  v2 = a1[3];
  if ( v2 != 0 && a2 < a1[6] )
    return v2 + a1[7] * a2;
  else
    return 0;
}
