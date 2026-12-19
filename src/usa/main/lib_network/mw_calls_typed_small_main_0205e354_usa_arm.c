/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiSendOrBufferString main_02060de8_usa_call
#define gpiPeerPingReplyCallback main_02066b60_usa_call
#define gpiProfilesTableCompare main_02066c54_usa_body
#define gpiProfileMapCallback main_02067220_usa_call
#define gsifree target_0205122c
#define Strlen_020ab40c target_020ab40c
#define ArrayFree target_0204f7b8
#define gpiAppendStringToBufferLen target_02060af8
#define gpiSendOrBufferStringLen target_02060ce8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ArrayFree();
extern int gsifree();
extern int gpiAppendStringToBufferLen();
extern int target_02060b9c();
extern int gpiSendOrBufferStringLen();
extern int Strlen_020ab40c();

u32 main_0205e354_usa(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg1 + 8u) = 0u;
    *(volatile u32 *)(arg1 + 0xcu) = 0u;
    *(volatile u32 *)(arg1 + 0x14u) = 0u;
    *(volatile u32 *)(arg1 + 0x18u) = 0u;
    *(volatile u32 *)(arg1 + 0x1cu) = 0u;
    return 1u;
}

int  main_02060b9c_usa_call(int a1, int *a2, int a3)
{
  int v6;

  v6 = Strlen_020ab40c(a3);
  return gpiAppendStringToBufferLen(a1, a2, a3, v6);
}

u32 main_02060ce0_usa_call(void)
{
    return 0u;
}

int  gpiSendOrBufferString(int *a1, int a2, int a3)
{
  int v6;

  v6 = Strlen_020ab40c(a3);
  return gpiSendOrBufferStringLen(a1, a2, a3, v6);
}

int  main_02063b68_usa_call(int a1, int a2, int a3)
{
  int v4;
  int result;

  v4 = *(u32 *)a1;
  result = target_02060b9c(a1, (int *)(*(u32 *)a1 + 1504), a2);
  if ( result == 0 )
  {
    result = target_02060b9c(a1, (int *)(v4 + 1504), a3);
    if ( result == 0 )
      return 0;
  }
  return result;
}

int  main_02063ba8_usa_call(int a1, int a2, int a3)
{
  int v4;
  int result;

  v4 = *(u32 *)a1;
  result = target_02060b9c(a1, (int *)(*(u32 *)a1 + 1520), a2);
  if ( result == 0 )
  {
    result = target_02060b9c(a1, (int *)(v4 + 1520), a3);
    if ( result == 0 )
      return 0;
  }
  return result;
}

int  main_02064c80_usa_call(int *a1)
{
  gsifree(*a1);
  *a1 = 0;
  gsifree(a1[1]);
  a1[1] = 0;
  return 0;
}

int  main_0206656c_usa_call(int *a1)
{
  gsifree(*a1);
  *a1 = 0;
  return 0;
}

void gpiPeerPingReplyCallback(void)
{
}

int  gpiProfilesTableCompare(u32 *a1, u32 *a2)
{
  return *a1 - *a2;
}

int  gpiProfileMapCallback(int a1, int a2)
{
  return (*(int ( **)(u32, int, u32))(a2 + 4))(*(u32 *)a2, a1, *(u32 *)(a2 + 8));
}

int  main_020672fc_usa_call(int a1)
{
  gsifree(*(u32 *)(a1 + 12));
  *(u32 *)(a1 + 12) = 0;
  gsifree(*(u32 *)(a1 + 8));
  *(u32 *)(a1 + 8) = 0;
  return gsifree(a1);
}

int  main_02067330_usa_call(int a1)
{
  gsifree(*(u32 *)(a1 + 8));
  *(u32 *)(a1 + 8) = 0;
  gsifree(*(u32 *)(a1 + 12));
  *(u32 *)(a1 + 12) = 0;
  gsifree(*(u32 *)(a1 + 16));
  *(u32 *)(a1 + 16) = 0;
  gsifree(*(u32 *)(a1 + 20));
  *(u32 *)(a1 + 20) = 0;
  ArrayFree(*(u32 **)(a1 + 56));
  *(u32 *)(a1 + 56) = 0;
  return gsifree(a1);
}
