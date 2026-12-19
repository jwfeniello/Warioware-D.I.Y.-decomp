/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_ClearGT2ConnectionList ov030_02217a2c_usa_call
#define DWCi_GetGT2ConnectionByIdx ov030_02217a5c_usa
#define DWCi_GetConnectionInfoByIdx ov030_02217ad4_usa
#define DWCi_StopResendingMatchCommand ov030_0221be9c_usa_call
#define DWCi_ClearQR2Key ov030_0221bf78_usa_call
#define DWCi_ProcessMatchSCClosing ov030_0221c2e8_usa_call
#define DWCi_GetAllAIDList ov030_0221c57c_usa_call
#define FillWords_02095524 target_02095524
#define gpGetInfo target_0205d740
#define qr2_send_statechanged target_02071188
#define DWCi_IsValidAID target_02217ae4
#define DWCi_CancelPreConnectedServerProcess target_0221f044
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int gpGetInfo();
extern int target_0206c9f4();
extern int qr2_send_statechanged();
extern int FillWords_02095524();
extern int DWCi_IsValidAID();
extern int target_02217b48();
extern int DWCi_CancelPreConnectedServerProcess();
extern int target_02221b20();

int  ov030_02217860_usa_call(char a1)
{
  if ( *(u32 *)0x2252874u == 0 )
    return 0;
  if ( (*(u32 *)(*(u32 *)0x2252874u + 1640) & (1 << a1)) != 0 )
    return DWCi_IsValidAID();
  return 0;
}

int ov030_02217898_usa_call()
{
  if ( *(u32 *)0x2252874u != 0 )
    return *(u32 *)(*(u32 *)0x2252874u + 36);
  else
    return 0;
}

int ov030_022179e0_usa_call()
{
  return *(unsigned char *)(target_0206c9f4() + 1);
}

int ov030_022179f0_usa_call()
{
  return *(unsigned char *)target_0206c9f4();
}

int DWCi_ClearGT2ConnectionList()
{
  FillWords_02095524(0, 0x225287cu, 128);
  return FillWords_02095524(0, 0x22528fcu, 256);
}

u32 DWCi_GetGT2ConnectionByIdx(u32 arg0)
{
    return (0x225287cu + (arg0 << 2));
}

u32 DWCi_GetConnectionInfoByIdx(u32 arg0)
{
    return (0x22528fcu + (arg0 << 3));
}

u32 ov030_02217b2c_usa(void)
{
    u32 v0 = *(volatile u32 *)0x2252874u;
    *(volatile u8 *)(v0 + 0x2cu) = 0u;
    return v0;
}

void ov030_02217b44_usa_call(void)
{
}

int  ov030_02217de8_usa_call(int a1, int a2)
{
  int v4;

  v4 = *(u32 *)(*(u32 *)0x2252874u + 40);
  if ( v4 != 4 )
    target_02217b48(v4);
  return (*(int ( **)(int, int, u32))(*(u32 *)0x2252874u + 120))(a1, a2, *(u32 *)(*(u32 *)0x2252874u + 124));
}

int  ov030_02219608_usa_call(int a1, u32 *a2)
{
  return gpGetInfo(a1, *a2, 0, 0, 0x221a554u, 0);
}

int  DWCi_StopResendingMatchCommand(int a1)
{
  int v1;
  int result;

  v1 = target_02221b20(a1);
  *(u8 *)(v1 + 972) = -1;
  result = target_02221b20(v1);
  *(u8 *)(result + 973) = 0;
  return result;
}

int  DWCi_ClearQR2Key(int a1)
{
  int result;
  int v2;
  int v3;
  int v4;

  result = *(unsigned char *)(target_02221b20(a1) + 21);
  if ( result != 2 )
  {
    v2 = target_02221b20(result);
    *(u8 *)(v2 + 20) = 0;
    v3 = target_02221b20(v2);
    *(u8 *)(v3 + 22) = 0;
    v4 = target_02221b20(v3);
    return qr2_send_statechanged(*(u32 *)(v4 + 16));
  }
  return result;
}

int  DWCi_ProcessMatchSCClosing(int a1)
{
  int result;

  result = *(unsigned char *)(target_02221b20(a1) + 424);
  if ( result != 2 )
    return DWCi_CancelPreConnectedServerProcess(a1);
  return result;
}

int  DWCi_GetAllAIDList(int *a1)
{
  int v2;
  int v4;

  v2 = target_02221b20(a1);
  if ( v2 == 0 )
    return 0;
  v4 = target_02221b20(v2) + 720;
  *a1 = v4;
  return *(unsigned char *)(target_02221b20(v4) + 13) + 1;
}
