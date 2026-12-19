/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCLi_GetCtrlPipe main_020785b0_usa_body
#define SOCLi_SendCommandPacketToCtrlPipe main_02078610_usa_call
#define SOCLi_GetSizeCommandPipe main_02078918_usa_call
#define SOCLi_ConsumeCPSBuffer main_020792d8_usa_call
#define SOCLi_SendCommandPacket target_020785c4
#define SOCL_ReadFrom target_02078d0c
#define SOCL_WriteTo target_0207956c
#define CPS_SocConsume target_0207e444
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define InitQueueStruct target_02093954
#define ClearQuad_02093bcc target_02093bcc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_020785b0();
extern int SOCLi_SendCommandPacket();
extern int target_02078918();
extern int SOCL_ReadFrom();
extern int SOCL_WriteTo();
extern int target_0207a4d8();
extern int CPS_SocConsume();
extern int OS_CreateThread();
extern int OS_WakeupThreadDirect();
extern int InitQueueStruct();
extern int ClearQuad_02093bcc();
extern int DisableIrq();
extern int SetIrqDisableBit();

int  SOCLi_GetCtrlPipe(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 100);
  if ( v1 == 0 )
    return *(u32 *)(a1 + 104);
  return v1;
}

int  SOCLi_SendCommandPacketToCtrlPipe(int a1, int a2)
{
  int v3;

  v3 = target_020785b0(a1);
  return SOCLi_SendCommandPacket(v3, a2);
}

int  SOCLi_GetSizeCommandPipe(unsigned short *a1)
{
  int v2;

  v2 = target_0207a4d8(4 * *((unsigned char *)a1 + 3));
  return v2 + target_0207a4d8(*a1);
}

int  main_02078a3c_usa_call(int a1, u32 *a2, int a3)
{
  int v3;

  v3 = a1;
  if ( a3 == 0 )
    a1 = 0;
  a2[1] = a1;
  *a2 = a3;
  return v3 + target_0207a4d8(a3);
}

int  main_02078a64_usa_call(int a1, int a2, unsigned short *a3)
{
  int v6;

  v6 = target_02078918(a3);
  InitQueueStruct(a2, a1, *((unsigned char *)a3 + 3));
  ClearQuad_02093bcc(a2 + 224);
  OS_CreateThread(a2 + 32, 0x20786d0u, a2, a1 + v6, *a3, *((unsigned char *)a3 + 2));
  OS_WakeupThreadDirect(a2 + 32);
  return a1 + v6;
}

int  SOCLi_ConsumeCPSBuffer(int a1)
{
  int v1;
  int v2;
  int v3;
  int v4;
  int v5;

  v1 = *(u32 *)(a1 + 100);
  v2 = DisableIrq(a1);
  v3 = *(u32 *)(v1 + 248);
  v4 = v2;
  if ( v3 != 0 )
  {
    v5 = *(u32 *)(v1 + 248);
    *(u32 *)(v1 + 248) = 0;
    CPS_SocConsume(v5);
  }
  SetIrqDisableBit(v4);
  return v3;
}

u32 main_0207a4d8_usa(u32 arg0)
{
    return ((arg0 + 3u) & ~3u);
}

void main_0207a4fc_usa(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg0;
    *(volatile u32 *)(arg1 + 0x7cu) = v0;
    *(volatile u32 *)arg0 = arg1;
}

int  main_0207a6a8_usa_call(int a1, int a2, int a3, int a4)
{
  return SOCL_ReadFrom(a1, a2, a3, 0, 0, a4);
}

int  main_0207a75c_usa_call(int a1, int a2, int a3, char a4)
{
  return SOCL_WriteTo(a1, a2, a3, 0, 0, a4);
}

void main_0207ad40_usa(u32 arg0, u32 arg1)
{
    *(volatile u8 *)arg1 = (arg0 >> 24);
    *(volatile u8 *)(arg1 + 1u) = (arg0 >> 16);
    *(volatile u8 *)(arg1 + 2u) = (arg0 >> 8);
    *(volatile u8 *)(arg1 + 3u) = arg0;
}

void main_0207b060_usa_call(void)
{
}

u32 main_0207b064_usa_call(void)
{
    return 1u;
}

int  main_0207b43c_usa_call(short a1)
{
  int result;

  result = (unsigned short)(a1 ^ 0xffffu);
  if ( result == 0 )
    return 0xffffu;
  return result;
}

int  main_0207b5f8_usa_body(unsigned short *a1, unsigned short *a2)
{
  int i;
  int v3;
  int v4;
  int v5;

  for ( i = 0; i < 3; ++i )
  {
    v4 = *a1++;
    v3 = v4;
    v5 = *a2++;
    if ( v3 != v5 )
      return 1;
  }
  return 0;
}
