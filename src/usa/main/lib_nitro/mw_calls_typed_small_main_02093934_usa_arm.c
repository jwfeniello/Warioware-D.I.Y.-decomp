/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnZero_02093934 main_02093934_usa_call
#define SetCardCommandWord main_0209393c_usa_body
#define InitQueueStruct main_02093954_usa
#define ClearQuad_02093bcc main_02093bcc_usa
#define OSi_UnlockAllMutex main_02093cc4_usa_call
#define GetSharedTableEntryDC4 main_02094058_usa_body
#define GetSharedTableEntryDA0 main_0209406c_usa_body
#define OS_IsTickAvailable main_020945dc_usa
#define GetTimer0Counter main_020946f4_usa_body
#define GetGlobalU16_021d49c4 main_020947d0_usa
#define ClearWords0And8 main_020947e0_usa
#define SetVramCntH main_02094edc_usa
#define ResetAllDmaChannels main_02095308_usa_call
#define DmaFillWords32 main_02095408_usa_call
#define DmaFillHalfwords16 main_02095468_usa_call
#define InitSubsystemDefaults main_02095e8c_usa_call
#define GetFreeChannelCount main_02096910_usa_call
#define CallWithInterruptsDisabled main_0209692c_usa_call
#define InitPxiChannelAndWait main_02096950_usa_call
#define SendPxiCommand7Retry main_020969b0_usa_call
#define IncrementChannelCounter main_02096a90_usa_call
#define ReadSharedWordSecond main_02096b24_usa_call
#define ReadSharedWordFirst main_02096b50_usa_call
#define SND_GetWaveDataCount main_02096fe0_usa
#define MI_StopDma target_0209528c
#define MIi_DmaSetParams target_01ffe0c0
#define DC_InvalidateRange target_02093df0
#define MI_WaitDma target_02095224
#define MIi_CheckAnotherAutoDMA target_02095330
#define AssertValidDmaRange target_020953b4
#define PXI_IsCallbackReady target_020971b0
#define PopThreadQueueHead target_02092e48
#define OS_WakeupThread target_02093474
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define SVC_WaitByLoop target_02094bdc
#define CountIrqListEntries target_02096898
#define SND_CountReservedCommand target_020968d4
#define IsCommandAvailable target_02096a20
#define SNDi_CallAlarmHandler target_02096ae0
#define PXI_SetFifoRecvCallback target_02097164
#define PXI_SendWordByFifo target_020971d4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int MIi_DmaSetParams();
extern int PopThreadQueueHead();
extern int OS_WakeupThread();
extern int DC_InvalidateRange();
extern int DisableIrq();
extern int SetIrqDisableBit();
extern int SVC_WaitByLoop();
extern int target_02094edc();
extern int MI_WaitDma();
extern int MI_StopDma();
extern int MIi_CheckAnotherAutoDMA();
extern int AssertValidDmaRange();
extern int CountIrqListEntries();
extern int SND_CountReservedCommand();
extern int IsCommandAvailable();
extern int SNDi_CallAlarmHandler();
extern int PXI_SetFifoRecvCallback();
extern int PXI_IsCallbackReady();
extern int PXI_SendWordByFifo();

u32 ReturnZero_02093934(void)
{
    return 0u;
}

u32 SetCardCommandWord(void)
{
    *(volatile u32 *)0x20c7cc0u = 0x82000001u;
    return 0x82000001u;
}

void InitQueueStruct(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
    *(volatile u32 *)(arg0 + 0x14u) = arg2;
    *(volatile u32 *)(arg0 + 0x18u) = 0u;
    *(volatile u32 *)(arg0 + 0x1cu) = 0u;
}

void ClearQuad_02093bcc(u32 arg0)
{
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
    *(volatile u32 *)(arg0 + 0xcu) = 0u;
}

int  OSi_UnlockAllMutex(int a1)
{
  int result;
  int *v3;

  for ( result = *(u32 *)(a1 + 136); result != 0; result = *(u32 *)(a1 + 136) )
  {
    v3 = (int *)PopThreadQueueHead((int *)(a1 + 136));
    v3[3] = 0;
    v3[2] = 0;
    OS_WakeupThread(v3);
  }
  return result;
}

int  GetSharedTableEntryDC4(int a1)
{
  return *(u32 *)(4 * a1 + 0x27FFDC4);
}

int  GetSharedTableEntryDA0(int a1)
{
  return *(u32 *)(4 * a1 + 0x27FFDA0);
}

u32 OS_IsTickAvailable(void)
{
    u32 v0 = *(volatile u16 *)0x21d49b4u;
    return v0;
}

u32 GetTimer0Counter(void)
{
    u32 v0 = *(volatile u16 *)0x4000100u;
    return v0;
}

u32 GetGlobalU16_021d49c4(void)
{
    u32 v0 = *(volatile u16 *)0x21d49c4u;
    return v0;
}

void ClearWords0And8(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

void SetVramCntH(u32 arg0)
{
    *(volatile u8 *)0x4000247u = arg0;
}

int ResetAllDmaChannels()
{
  MI_StopDma(0);
  MI_StopDma(1);
  MI_StopDma(2);
  return MI_StopDma(3);
}

unsigned int  DmaFillWords32(unsigned int a1, int a2, int a3, unsigned int a4)
{
  unsigned int result;

  MIi_CheckAnotherAutoDMA(a1, 0x10000000);
  result = AssertValidDmaRange(a1, a2, a4, 0);
  if ( a4 != 0 )
  {
    MI_WaitDma(a1);
    return MIi_DmaSetParams(a1, a2, a3, 0x96600000u | (a4 >> 2));
  }
  return result;
}

unsigned int  DmaFillHalfwords16(unsigned int a1, int a2, int a3, unsigned int a4)
{
  unsigned int result;

  MIi_CheckAnotherAutoDMA(a1, 0x10000000);
  result = AssertValidDmaRange(a1, a2, a4, 0);
  if ( a4 != 0 )
  {
    MI_WaitDma(a1);
    return MIi_DmaSetParams(a1, a2, a3, 0x92600000u | (a4 >> 1));
  }
  return result;
}

int InitSubsystemDefaults()
{
  target_02094edc(3);
  return MI_StopDma(0);
}

int GetFreeChannelCount()
{
  int v0;

  v0 = CountIrqListEntries();
  return 256 - v0 - SND_CountReservedCommand();
}

int  CallWithInterruptsDisabled(int a1, int a2)
{
  int v3;

  v3 = DisableIrq();
  SNDi_CallAlarmHandler(a2);
  return SetIrqDisableBit(v3);
}

int InitPxiChannelAndWait()
{
  int v0;
  int result;

  v0 = PXI_SetFifoRecvCallback(7, 0x209692cu);
  result = IsCommandAvailable(v0);
  if ( result != 0 )
  {
    for ( result = PXI_IsCallbackReady(7, 1); result == 0; result = PXI_IsCallbackReady(7, 1) )
      SVC_WaitByLoop(0x64u);
  }
  return result;
}

int SendPxiCommand7Retry()
{
  int result;

  do
    result = PXI_SendWordByFifo(7, 0, 0);
  while ( result < 0 );
  return result;
}

int  IncrementChannelCounter(int a1)
{
  char *v1;
  int result;

  v1 = (char *)0x21d6500u + 12 * a1;
  result = (unsigned char)v1[8] + 1;
  v1[8] = result;
  return result;
}

int ReadSharedWordSecond()
{
  DC_InvalidateRange(*(u32 *)0x21d6560u + 4, 4);
  return *(u32 *)(*(u32 *)0x21d6560u + 4);
}

int ReadSharedWordFirst()
{
  DC_InvalidateRange(*(u32 *)0x21d6560u, 4);
  return *(u32 *)*(u32 *)0x21d6560u;
}

u32 SND_GetWaveDataCount(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 0x38u);
    return v0;
}
