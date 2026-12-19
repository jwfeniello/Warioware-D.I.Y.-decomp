/* SOCL: command pipes of a socket; small SOC and CPS helpers. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SOCLi_GetCtrlPipe main_020785b0_usa_body
#define SOCLi_SendCommandPacketToCtrlPipe main_02078610_usa_call
#define SOCLi_GetSizeCommandPipe main_02078918_usa_call
#define SOCLi_InitSocketBuffer main_02078a3c_usa_call
#define SOCLi_InitCommandPipe main_02078a64_usa_call
#define SOCLi_ConsumeCPSBuffer main_020792d8_usa_call
#define SOCLi_RoundUp4 main_0207a4d8_usa
#define SOCLi_SocketRegisterList main_0207a4fc_usa
#define SOC_Recv main_0207a6a8_usa_call
#define SOC_Send main_0207a75c_usa_call
#define SOC_U32to4U8 main_0207ad40_usa
#define empty_func main_0207b060_usa_call
#define default_link_is_on main_0207b064_usa_call
#define invert_checksum main_0207b43c_usa_call
#define maccmp main_0207b5f8_usa_body
#define SOCLi_SendCommandPacket target_020785c4
#define SOCL_ReadFrom target_02078d0c
#define SOCL_WriteTo target_0207956c
#define CPS_SocConsume target_0207e444
#define OS_CreateThread target_02093140
#define OS_WakeupThreadDirect target_020934dc
#define OS_InitMessageQueue target_02093954
#define OS_InitMutex target_02093bcc
#define OS_DisableInterrupts target_02094b6c
#define OS_RestoreInterrupts target_02094b80
#define SOCLi_CommandPacketHandler target_020786d0
/* NAMES END */
#include "wwdiy/net_stack.h"

/* The build resolves calls by address, so a call to a function of this very
 * file goes through these names. */
#define CallSOCLi_GetCtrlPipe target_020785b0
#define CallSOCLi_GetSizeCommandPipe target_02078918
#define CallSOCLi_RoundUp4 target_0207a4d8

extern int SOCLi_SendCommandPacket();
extern int SOCL_ReadFrom();
extern int SOCL_WriteTo();
extern int CPS_SocConsume();
extern int OS_CreateThread();
extern int OS_WakeupThreadDirect();
extern int OS_InitMessageQueue();
extern int OS_InitMutex();
extern int OS_DisableInterrupts();
extern int OS_RestoreInterrupts();
extern void SOCLi_CommandPacketHandler();
extern SoclCommandPipe *CallSOCLi_GetCtrlPipe();
extern int CallSOCLi_GetSizeCommandPipe();
extern int CallSOCLi_RoundUp4();

/* The pipe that takes commands about the socket itself: the receive pipe, or
 * the send pipe of a socket that has no other. */
SoclCommandPipe *SOCLi_GetCtrlPipe(SoclSocket *socket)
{
  SoclCommandPipe *pipe;

  pipe = socket->receivePipe;
  if ( pipe == 0 )
    return socket->sendPipe;
  return pipe;
}

int SOCLi_SendCommandPacketToCtrlPipe(SoclSocket *socket, SoclCommand *command)
{
  SoclCommandPipe *pipe;

  pipe = CallSOCLi_GetCtrlPipe(socket);
  return SOCLi_SendCommandPacket(pipe, command);
}

/* Bytes a pipe needs behind it: its message queue and its thread's stack. */
int SOCLi_GetSizeCommandPipe(SoclPipeParam *param)
{
  int queueSize;

  queueSize = CallSOCLi_RoundUp4(4 * param->queueLength);
  return queueSize + CallSOCLi_RoundUp4(param->stackSize);
}

/* Gives `size` bytes at `memory` to a buffer; returns what is left. */
int SOCLi_InitSocketBuffer(int memory, SoclBuffer *buffer, int size)
{
  int start;

  start = memory;
  if ( size == 0 )
    memory = 0;
  buffer->data = memory;
  buffer->size = size;
  return start + CallSOCLi_RoundUp4(size);
}

/* Sets up a pipe and starts its thread; returns the memory left. */
int SOCLi_InitCommandPipe(int memory, SoclCommandPipe *pipe, SoclPipeParam *param)
{
  int size;

  size = CallSOCLi_GetSizeCommandPipe(param);
  OS_InitMessageQueue(pipe->queue, memory, param->queueLength);
  OS_InitMutex(pipe->inUse);
  OS_CreateThread(pipe->thread, SOCLi_CommandPacketHandler, pipe, memory + size, param->stackSize, param->priority);
  OS_WakeupThreadDirect(pipe->thread);
  return memory + size;
}

/* Gives the bytes that were read back to the TCP window; returns how many. */
int SOCLi_ConsumeCPSBuffer(SoclSocket *socket)
{
  SoclCommandPipe *pipe;
  int irq;
  int count;
  int oldIrq;
  int consumed;

  pipe = socket->receivePipe;
  irq = OS_DisableInterrupts(socket);
  count = pipe->consumed;
  oldIrq = irq;
  if ( count != 0 )
  {
    consumed = pipe->consumed;
    pipe->consumed = 0;
    CPS_SocConsume(consumed);
  }
  OS_RestoreInterrupts(oldIrq);
  return count;
}

u32 SOCLi_RoundUp4(u32 size)
{
    return ((size + 3u) & ~3u);
}

/* Puts a socket in front of a list. */
void SOCLi_SocketRegisterList(SoclSocket **list, SoclSocket *socket)
{
    socket->next = *list;
    *list = socket;
}

/* Read and write on a connected socket. */
int SOC_Recv(int socket, void *buffer, int length, int flags)
{
  return SOCL_ReadFrom(socket, buffer, length, 0, 0, flags);
}

int SOC_Send(int socket, void *buffer, int length, char flags)
{
  return SOCL_WriteTo(socket, buffer, length, 0, 0, flags);
}

/* Splits an address into bytes, the most significant first. */
void SOC_U32to4U8(u32 value, u8 *bytes)
{
    bytes[0] = (value >> 24);
    bytes[1] = (value >> 16);
    bytes[2] = (value >> 8);
    bytes[3] = value;
}

/* CPS: stand-ins for callbacks the user did not give. */
void empty_func(void)
{
}

u32 default_link_is_on(void)
{
    return 1u;
}

/* Final step of an IP checksum; 0 is sent as 0xFFFF. */
int invert_checksum(short sum)
{
  int result;

  result = (unsigned short)(sum ^ 0xffffu);
  if ( result == 0 )
    return 0xffffu;
  return result;
}

/* 0 if two MAC addresses are the same. */
int maccmp(unsigned short *left, unsigned short *right)
{
  int i;
  int a;
  int next;
  int b;

  for ( i = 0; i < 3; ++i )
  {
    next = *left++;
    a = next;
    b = *right++;
    if ( a != b )
      return 1;
  }
  return 0;
}
