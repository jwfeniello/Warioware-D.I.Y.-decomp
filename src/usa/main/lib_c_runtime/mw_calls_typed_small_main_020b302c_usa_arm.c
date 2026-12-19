/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnIntMax main_020b302c_usa
#define DoNothing_020b48b4 main_020b48b4_usa_call
#define ReturnZero_020b4974 main_020b4974_usa_call
#define DoNothing_020b5ad4 main_020b5ad4_usa_call
#define FreeAndReturnSelf_020b5e84 main_020b5e84_usa_call
#define GetStaticDataAddress main_020b5e98_usa
#define DoNothing_020b607c main_020b607c_usa_call
#define DestructAndReturnSelf_020b60b0 main_020b60b0_usa_call
#define DestroyAndFree_020b60c4 main_020b60c4_usa_call
#define DestructAndReturnSelf_020b60e0 main_020b60e0_usa_call
#define DestructWrapper_020b60f4 main_020b60f4_usa_call
#define DestroyAndFree_020b6108 main_020b6108_usa_call
#define DestructWrapper_020b6124 main_020b6124_usa_call
#define DestroyAndFree_020b6138 main_020b6138_usa_call
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int OperatorDelete_02002878();
extern int target_020b607c();
extern int target_020b60e0();

u32 ReturnIntMax(void)
{
    return (~0x80000000u);
}

void DoNothing_020b48b4(void)
{
}

u32 ReturnZero_020b4974(void)
{
    return 0u;
}

void DoNothing_020b5ad4(void)
{
}

int  FreeAndReturnSelf_020b5e84(int a1)
{
  OperatorDelete_02002878(a1);
  return a1;
}

u32 GetStaticDataAddress(void)
{
    return 0x20c8724u;
}

void DoNothing_020b607c(void)
{
}

int  DestructAndReturnSelf_020b60b0(int a1)
{
  target_020b607c();
  return a1;
}

int  DestroyAndFree_020b60c4(int a1)
{
  target_020b607c();
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestructAndReturnSelf_020b60e0(int a1)
{
  target_020b607c();
  return a1;
}

int  DestructWrapper_020b60f4(int a1)
{
  target_020b60e0(a1);
  return a1;
}

int  DestroyAndFree_020b6108(int a1)
{
  target_020b60e0(a1);
  OperatorDelete_02002878(a1);
  return a1;
}

int  DestructWrapper_020b6124(int a1)
{
  target_020b60e0(a1);
  return a1;
}

int  DestroyAndFree_020b6138(int a1)
{
  target_020b60e0(a1);
  OperatorDelete_02002878(a1);
  return a1;
}
