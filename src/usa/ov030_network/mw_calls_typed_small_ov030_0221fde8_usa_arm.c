/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_RestartFromTimeout ov030_0221fde8_usa_call
#define DWCi_CloseAllConnectionsByTimeout ov030_0221ff4c_usa_call
#define DWCi_HandleQR2Error ov030_02221088_usa_call
#define DWCi_QR2PlayerKeyCallback ov030_02221418_usa_call
#define DWCi_QR2TeamKeyCallback ov030_0222141c_usa_call
#define DWCi_QR2CountCallback ov030_022214c4_usa_call
#define DWCi_QR2PublicAddrCallback ov030_022214d8_usa_call
#define DWCi_NNProgressCallback ov030_022216b8_usa_call
#define strncpy target_020ab4f0
#define DWCi_IsError target_02215b50
#define DWCi_SetError target_02215b6c
#define DWCi_GetGT2Connection target_0221797c
#define DWCi_StopLogin target_0221854c
#define DWCi_StopMatching target_0221bebc
#define DWCi_RestartFromCancel target_0221fce8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int target_0205a3c8();
extern int target_0206c938();
extern int target_0206c9cc();
extern int strncpy();
extern int DWCi_IsError();
extern int DWCi_SetError();
extern int target_02217898();
extern int DWCi_GetGT2Connection();
extern int DWCi_StopLogin();
extern int target_02219534();
extern int DWCi_StopMatching();
extern int DWCi_RestartFromCancel();
extern int target_0221ff4c();
extern int target_02221b20();

int  DWCi_RestartFromTimeout(int a1)
{
  int result;

  result = *(unsigned char *)(target_02221b20(a1) + 21);
  if ( result != 2 )
  {
    result = *(unsigned char *)(target_02221b20(result) + 21);
    if ( result != 3 )
    {
      target_0221ff4c();
      return DWCi_RestartFromCancel(1);
    }
  }
  return result;
}

int  DWCi_CloseAllConnectionsByTimeout(int a1)
{
  int v1;
  int v2;
  int v3;
  int result;

  v1 = target_02221b20(a1);
  *(u8 *)(v1 + 424) = 2;
  v2 = target_02221b20(v1);
  v3 = target_0206c938(**(u32 **)(v2 + 4));
  result = target_02221b20(v3);
  *(u8 *)(result + 424) = 0;
  return result;
}

int  DWCi_HandleQR2Error(int a1)
{
  int v1;
  int v2;
  int v5;

  if ( a1 == 0 )
    return 0;
  switch ( a1 )
  {
    case 1:
      v2 = 6;
      v1 = -50;
      break;
    case 2:
      v2 = 6;
      v1 = -60;
      break;
    case 3:
      v2 = 6;
      v1 = -30;
      break;
    case 4:
      v2 = 6;
      v1 = -80;
      break;
    case 5:
      v2 = 6;
      v1 = -20;
      break;
    default:
      break;
  }
  v5 = target_02217898();
  switch ( v5 )
  {
    case 2:
      DWCi_StopLogin(v2, v1 - 64000);
      break;
    case 4:
      target_02219534(v2, v1 + 0xfffedef0u);
      break;
    case 5:
      DWCi_StopMatching(v2, v1 + 0xfffeb7e0u);
      break;
    default:
      DWCi_SetError(v2, v1 + 0xfffe90d0u);
      break;
  }
  return a1;
}

void DWCi_QR2PlayerKeyCallback(void)
{
}

void DWCi_QR2TeamKeyCallback(void)
{
}

u32 DWCi_QR2CountCallback(void)
{
    return 0u;
}

int  DWCi_QR2PublicAddrCallback(int a1, short a2)
{
  int v4;
  int result;

  v4 = target_02221b20(a1);
  *(u32 *)(v4 + 28) = a1;
  result = target_02221b20(v4);
  *(u16 *)(result + 26) = a2;
  return result;
}

void DWCi_NNProgressCallback(void)
{
}

u32 ov030_02221b44_usa(void)
{
    *(volatile u32 *)0x2253194u = 0u;
    *(volatile u32 *)(0x2253194u + 4u) = 0u;
    return 0x2253194u;
}

int  ov030_02221f70_usa_call(int a1, short a2, int a3)
{
  int result;

  result = strncpy(a1 + 6, 0x2250950u, 2);
  *(u16 *)(a1 + 4) = a2;
  *(u32 *)a1 = a3;
  return result;
}

int  ov030_022222f8_usa_call(int a1)
{
  return *(u32 *)0x225319cu + 48 * a1;
}

int  ov030_02222310_usa_call(int a1)
{
  return *(unsigned char *)(*(u32 *)0x225319cu + 48 * a1 + 28);
}

int  ov030_0222232c_usa_call(int a1)
{
  return *(unsigned char *)(*(u32 *)0x225319cu + 48 * a1 + 29);
}

int  ov030_0222272c_usa_call(int a1)
{
  int v1;
  int result;

  v1 = DWCi_GetGT2Connection(a1);
  result = target_0206c9cc(v1) + 0xfffffdf9u;
  if ( result <= 0 )
    return 0;
  return result;
}

int ov030_022227b4_usa_call()
{
  if ( DWCi_IsError() )
    return 0;
  target_0205a3c8();
  return 1;
}
