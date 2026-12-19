/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestWorkerStop main_02021ac4_usa_call
#define QueueWorkerCommand1 main_020223ec_usa_body
#define QueueWorkerCommand2 main_02022410_usa_body
#define SetWorkerCommand5 main_02022434_usa_body
#define QueueWorkerCommand8 main_02022460_usa_body
#define SetPendingCommand10 main_02022484_usa_body
#define SetTransferCommandParams main_020224a0_usa_body
#define SetConnectionCommandParams main_020224dc_usa_body
#define OnFriendStatusChanged main_02024660_usa_call
#define SetPendingFlagFC6 main_02025320_usa
#define CreateTransferWorker main_020262ec_usa_call
#define GetTransferContext_020263a8 main_020263a8_usa
#define GetTransferContext_020263b8 main_020263b8_usa_call
#define Call_InitSaveWorkerSession main_020263d8_usa_call
#define Transfer_GetByte31F8 main_02026428_usa_body
#define ClearTransferFlag31F8 main_02026438_usa_body
#define Transfer_GetByte31A8 main_0202644c_usa_body
#define Transfer_GetWord31A4 main_0202645c_usa_body
#define Transfer_GetByte31A9 main_0202648c_usa_body
#define Transfer_GetByte31AA main_0202649c_usa_body
#define Transfer_GetWord31B0 main_02026504_usa_body
#define Transfer_GetWord31B4 main_02026514_usa_body
#define Transfer_GetWord31BC main_02026524_usa_body
#define GetInnerFieldF9C main_0202655c_usa
#define OperatorNew target_02002840
#define ConstructTransferWorker target_02020e00
#define RunWfcSetupUtility target_020211f4
#define ClearTransferEvents target_02023c3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorNew();
extern int ConstructTransferWorker();
extern int RunWfcSetupUtility();
extern int ClearTransferEvents();

int  RequestWorkerStop(int result)
{
  *(u8 *)(result + 12566) = 1;
  if ( *(u8 *)(result + 12714) != 0 )
    return ClearTransferEvents(result);
  return result;
}

u32 * QueueWorkerCommand1(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 1;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * QueueWorkerCommand2(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 2;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * SetWorkerCommand5(int a1, int a2, int a3, int a4, int a5, int a6)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 5;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  return result;
}

u32 * QueueWorkerCommand8(int a1, int a2, int a3, int a4, int a5)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 8;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  return result;
}

u32 * SetPendingCommand10(int a1, int a2, int a3, int a4)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 10;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  return result;
}

u32 * SetTransferCommandParams(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 11;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  result[102] = a7;
  result[103] = a8;
  return result;
}

u32 * SetConnectionCommandParams(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
  u32 *result;

  result = (u32 *)(a1 + 12288);
  result[96] = 12;
  result[97] = a2;
  result[98] = a3;
  result[99] = a4;
  result[100] = a5;
  result[101] = a6;
  result[102] = a7;
  return result;
}

void OnFriendStatusChanged(void)
{
}

void SetPendingFlagFC6(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xfc6u) = 1u;
    *(volatile u8 *)(arg0 + 0xfc1u) = 0u;
}

int * CreateTransferWorker(int *a1)
{
  int v2;

  v2 = OperatorNew(0x31fcu);
  if ( v2 != 0 )
    v2 = ConstructTransferWorker(v2);
  *a1 = v2;
  return a1;
}

u32 GetTransferContext_020263a8(void)
{
    u32 v0 = *(volatile u32 *)0x21a2b38u;
    return v0;
}

u32 GetTransferContext_020263b8(void)
{
    u32 v0 = *(volatile u32 *)0x21a2b38u;
    return v0;
}

int  Call_InitSaveWorkerSession(u8 **a1, int a2, unsigned int a3, unsigned int a4, unsigned int a5)
{
  return RunWfcSetupUtility(*a1, a2, a3, a4, a5);
}

int  Transfer_GetByte31F8(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12792);
}

int  ClearTransferFlag31F8(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 504) = 0;
  return result;
}

int  Transfer_GetByte31A8(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12712);
}

int  Transfer_GetWord31A4(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12708);
}

int  Transfer_GetByte31A9(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12713);
}

int  Transfer_GetByte31AA(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12714);
}

int  Transfer_GetWord31B0(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12720);
}

int  Transfer_GetWord31B4(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12724);
}

int  Transfer_GetWord31BC(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12732);
}

u32 GetInnerFieldF9C(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0xf9cu);
    return v1;
}
