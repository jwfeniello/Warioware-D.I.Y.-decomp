/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetInnerFieldFAC main_02026568_usa
#define GetInnerField94 main_020265a4_usa
#define Transfer_GetField9C main_020265c0_usa
#define TransferCommitFriendCode main_02026674_usa_call
#define LookUpSaveRecordSlot main_0202669c_usa_call
#define Transfer_GetByte31E4 main_020266f4_usa_body
#define Transfer_GetByte31E7 main_02026714_usa_body
#define SetTransferFlag314B main_02026724_usa_body
#define SetPendingRequest main_02026748_usa_body
#define RequestWithFlag main_02026764_usa_call
#define Transfer_GetWord31E8 main_02026780_usa_body
#define SetTransferRequest15D main_02026790_usa_body
#define SetTransferRequest16C main_020267b0_usa_body
#define Transfer_GetByte31F7 main_020267f0_usa_body
#define SetTransferFlag317E main_02026800_usa_body
#define DestructLidStateHolder main_020268fc_usa_call
#define SetByteFlagTrue main_02026df8_usa
#define SetByteFlagFalse main_02026e04_usa
#define ConstructStreamBase main_02027398_usa_body
#define DoNothing_02027bb4 main_02027bb4_usa_call
#define DrawGameApp main_02027d14_usa_body
#define ClearGameAppFrameReady main_02027d28_usa
#define CommitFriendCodeEntry target_020220cc
#define FindOrInsertSaveRecordEntry target_02022154
#define InitLidState target_0202695c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int CommitFriendCodeEntry();
extern int FindOrInsertSaveRecordEntry();
extern int target_02026748();
extern int InitLidState();

u32 GetInnerFieldFAC(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0xfacu);
    return v1;
}

u32 GetInnerField94(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0x94u);
    return v1;
}

u32 Transfer_GetField9C(u32 arg0)
{
    u32 v0 = *(volatile u32 *)arg0;
    u32 v1 = *(volatile u32 *)(v0 + 0x9cu);
    u32 v2 = *(volatile u32 *)(v0 + 0xa0u);
    return v1;
}

int  TransferCommitFriendCode(int *a1, int a2, int a3, int a4, int a5, unsigned char a6)
{
  return CommitFriendCodeEntry(*a1, a2, a3, a4, a5, a6);
}

int  LookUpSaveRecordSlot(int *a1, int a2, int a3, int a4, unsigned char a5)
{
  return FindOrInsertSaveRecordEntry(*a1, a2, a3, a4, a5);
}

int  Transfer_GetByte31E4(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12772);
}

int  Transfer_GetByte31E7(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12775);
}

int  SetTransferFlag314B(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 331) = 1;
  return result;
}

int  SetPendingRequest(int a1, int a2, int a3, int a4)
{
  int result;

  result = a1 + 12288;
  *(u8 *)(result + 333) = 1;
  *(u32 *)(result + 336) = a2;
  *(u32 *)(result + 340) = a3;
  *(u32 *)(result + 344) = a4;
  return result;
}

int  RequestWithFlag(int *a1, int a2, int a3, int a4)
{
  int v4;

  v4 = *a1;
  *(u8 *)(v4 + 12636) = 1;
  return target_02026748(v4, a2, a3, a4);
}

int  Transfer_GetWord31E8(int a1)
{
  return *(u32 *)(*(u32 *)a1 + 12776);
}

int  SetTransferRequest15D(u32 *a1, int a2, int a3, int a4)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 349) = 1;
  *(u32 *)(result + 352) = a2;
  *(u32 *)(result + 356) = a3;
  *(u32 *)(result + 360) = a4;
  return result;
}

int  SetTransferRequest16C(u32 *a1, int a2, int a3, int a4)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 364) = 1;
  *(u32 *)(result + 368) = a2;
  *(u32 *)(result + 372) = a3;
  *(u32 *)(result + 376) = a4;
  return result;
}

int  Transfer_GetByte31F7(int a1)
{
  return *(unsigned char *)(*(u32 *)a1 + 12791);
}

int  SetTransferFlag317E(u32 *a1)
{
  int result;

  result = *a1 + 12288;
  *(u8 *)(result + 382) = 1;
  return result;
}

int  DestructLidStateHolder(int a1)
{
  InitLidState();
  return a1;
}

void SetByteFlagTrue(u32 arg0)
{
    *(volatile u8 *)arg0 = 1u;
}

void SetByteFlagFalse(u32 arg0)
{
    *(volatile u8 *)arg0 = 0u;
}

int * ConstructStreamBase(int *result, int *a2)
{
  int v2;

  v2 = *a2;
  *result = *a2;
  *(int *)((char *)result + *(u32 *)(v2 - 12)) = a2[1];
  result[1] = 0;
  result[2] = 0;
  result[3] = 0;
  return result;
}

void DoNothing_02027bb4(void)
{
}

int  DrawGameApp(int a1)
{
  return (*(int ( **)(int))(*(u32 *)a1 + 40))(a1);
}

void ClearGameAppFrameReady(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0x1du) = 0u;
}
