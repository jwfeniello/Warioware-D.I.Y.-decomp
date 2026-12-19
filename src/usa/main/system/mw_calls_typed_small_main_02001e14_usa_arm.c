/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AllocPointerVectorStorage main_02001e14_usa_call
#define AllocPointerArrayOrPanic main_02001e74_usa_call
#define DeleteSceneObjectBase_0200206c main_0200206c_usa_call
#define DestructCompositeBase main_02002090_usa_call
#define ReplaceSceneMode main_02002288_usa
#define RequestSceneMode main_02002298_usa
#define ReturnToPreviousScene main_020022b0_usa
#define ResetSceneStack main_020022bc_usa
#define DoNothing_020022cc main_020022cc_usa_call
#define DoNothing_020025f8 main_020025f8_usa_call
#define DoNothing_020025fc main_020025fc_usa_call
#define CallChildVirtual2C main_02002600_usa_call
#define DestructSceneObjectBase_0200267c main_0200267c_usa_call
#define CallWithInterruptsDisabled_020026b8 main_020026b8_usa_call
#define DisableInterrupts main_02002700_usa_body
#define EnableInterrupts_02002718 main_02002718_usa_body
#define FreeHeapLocked main_0200274c_usa_call
#define DoNothing_02002780 main_02002780_usa_call
#define InitMainHeap main_02002784_usa_call
#define DoNothing_0200283c main_0200283c_usa_call
#define ClearDmaQueue main_02002890_usa
#define EnqueueDmaRequest main_02002b8c_usa_body
#define ConstructRandomState main_02002bcc_usa_call
#define ConstructRandomStateB main_02002bf0_usa_call
#define GetSharedTableEntryDC4 target_02094058
#define GetSharedTableEntryDA0 target_0209406c
#define AbortProgram target_020a78d0
#define Printf target_020aaedc
#define SeedMicrogameRandomState target_01ff813c
#define DeleteAllChildren target_02001a88
#define DestroyVector target_02001bf8
#define AllocFromHeapAndClear target_020027f8
#define OperatorNew target_02002840
#define OperatorDelete_02002878 target_02002878
#define NNS_FndCreateExpHeapEx target_02087e84
#define NNS_FndFreeToExpHeap target_02087ef8
#define OS_InitArena target_02093ee8
#define OS_SetArenaLo target_02094220
#define OS_InitAlloc target_02094234
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SeedMicrogameRandomState();
extern int DeleteAllChildren();
extern int DestroyVector();
extern int target_02001e74();
extern int target_02002090();
extern int target_02002700();
extern int target_02002718();
extern int AllocFromHeapAndClear();
extern int OperatorNew();
extern int OperatorDelete_02002878();
extern int target_02002bcc();
extern int NNS_FndCreateExpHeapEx();
extern int NNS_FndFreeToExpHeap();
extern int OS_InitArena();
extern int GetSharedTableEntryDC4();
extern int GetSharedTableEntryDA0();
extern int OS_SetArenaLo();
extern int OS_InitAlloc();
extern int AbortProgram();
extern int Printf();

int  AllocPointerVectorStorage(int *a1, unsigned int a2)
{
  int v4;
  int result;

  if ( a2 > 0x3FFFFFFF )
  {
    v4 = Printf(0x20bfd68u);
    AbortProgram(v4);
  }
  result = target_02001e74(a1 + 2, a2, 0);
  *a1 = result;
  a1[2] = a2;
  return result;
}

int  AllocPointerArrayOrPanic(int a1, int a2)
{
  int v2;
  int v3;

  v2 = OperatorNew(4 * a2);
  if ( v2 == 0 )
  {
    v3 = Printf(0x20bfca4u);
    AbortProgram(v3);
  }
  return v2;
}

int  DeleteSceneObjectBase_0200206c(int a1)
{
  target_02002090(a1, 0x20bfd94u);
  OperatorDelete_02002878(a1);
  return a1;
}

int * DestructCompositeBase(int *a1, int *a2)
{
  int v2;
  int v4;
  int v5;

  v2 = *a2;
  *a1 = *a2;
  v4 = a2[1];
  v5 = *(u32 *)(v2 - 12);
  *(int *)((char *)a1 + v5) = v4;
  DeleteAllChildren((int)a1, v5, v4, v2);
  DestroyVector((int)(a1 + 1));
  return a1;
}

void ReplaceSceneMode(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa0u) = 1u;
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
}

void RequestSceneMode(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa1u) = 1u;
    *(volatile u8 *)(arg0 + 0xa5u) = 0u;
    *(volatile u32 *)(arg0 + 0x70u) = arg1;
}

void ReturnToPreviousScene(u32 arg0)
{
    *(volatile u8 *)(arg0 + 0xa2u) = 1u;
}

void ResetSceneStack(u32 arg0, u32 arg1)
{
    *(volatile u8 *)(arg0 + 0xa4u) = 1u;
    *(volatile u32 *)(arg0 + 0x78u) = arg1;
}

void DoNothing_020022cc(void)
{
}

void DoNothing_020025f8(void)
{
}

void DoNothing_020025fc(void)
{
}

int  CallChildVirtual2C(int a1)
{
  int result;

  result = *(u32 *)(a1 + 36);
  if ( result != 0 )
    return (*(int ( **)(int))(*(u32 *)result + 44))(result);
  return result;
}

int * DestructSceneObjectBase_0200267c(int *a1)
{
  target_02002090(a1, (int *)0x20bfd94u);
  return a1;
}

int  CallWithInterruptsDisabled_020026b8(int a1, int a2, int a3)
{
  int v6;
  int v7;

  v6 = target_02002700();
  v7 = AllocFromHeapAndClear(0x20c88a0u, a1, a2, a3);
  if ( v6 != 0 )
    target_02002718();
  return v7;
}

u32 DisableInterrupts(void)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 0u;
    return v0;
}

u32 EnableInterrupts_02002718(void)
{
    u32 v0 = *(volatile u16 *)0x4000208u;
    *(volatile u16 *)0x4000208u = 1u;
    return v0;
}

int  FreeHeapLocked(int a1)
{
  int v2;
  int result;

  v2 = target_02002700();
  result = NNS_FndFreeToExpHeap(*(u32 *)0x20c88a0u, a1);
  if ( v2 != 0 )
    return target_02002718();
  return result;
}

void DoNothing_02002780(void)
{
}

int  InitMainHeap(int *a1)
{
  int v2;
  int v3;
  int v4;
  unsigned int v5;
  int v6;
  int result;

  OS_InitArena();
  v2 = GetSharedTableEntryDC4(0);
  v3 = GetSharedTableEntryDA0(0);
  v4 = OS_InitAlloc(0, v3, v2, 2);
  OS_SetArenaLo(0, v4);
  v5 = (GetSharedTableEntryDA0(0) + 15) & 0xFFFFFFF0;
  v6 = GetSharedTableEntryDC4(0);
  result = NNS_FndCreateExpHeapEx(v5, (v6 & 0xFFFFFFF0) - v5, 0);
  *a1 = result;
  return result;
}

void DoNothing_0200283c(void)
{
}

void ClearDmaQueue(u32 arg0)
{
    *(volatile u32 *)(arg0 + 0xc00u) = 0u;
}

int  EnqueueDmaRequest(int result, u32 *a2)
{
  int v2;
  u32 *v3;

  if ( a2[2] != 0 )
  {
    v2 = *(u32 *)(result + 3072);
    *(u32 *)(result + 3072) = v2 + 1;
    v3 = (u32 *)(result + 16 * v2);
    *v3 = *a2;
    v3[1] = a2[1];
    v3[2] = a2[2];
    result = a2[3];
    v3[3] = result;
  }
  return result;
}

u32 * ConstructRandomState(u32 *a1, int a2)
{
  SeedMicrogameRandomState(a1, a2);
  a1[6] = 0;
  a1[7] = 0;
  a1[8] = 0;
  return a1;
}

u32 * ConstructRandomStateB(u32 *a1, int a2)
{
  target_02002bcc(a1, a2);
  return a1;
}
