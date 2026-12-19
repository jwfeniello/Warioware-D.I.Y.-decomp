/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveDownThen main_0200f388_usa_call
#define ConstructDisplayContainer main_0200fe84_usa_call
#define ConstructDisplayContainerB main_0200feb4_usa_call
#define ClearWordTriple_0200fee4 main_0200fee4_usa_call
#define GetVectorElementPtr main_0200ffe0_usa_call
#define GetVectorLastElementPtr main_0200fff4_usa_call
#define ConstructDisplayObject target_0200dc94
#define MoveDisplayObjectByThen target_0200f2cc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int ConstructDisplayObject();
extern int MoveDisplayObjectByThen();
extern int target_0200fee4();

int  MoveDownThen(int a1, short a2, int a3, int a4, int a5, int a6)
{
  return MoveDisplayObjectByThen(a1, a2, 0, a3, a4, a5, a6);
}

int  ConstructDisplayContainer(int a1)
{
  ConstructDisplayObject(a1);
  *(u32 *)a1 = 0x20c085cu;
  target_0200fee4(a1 + 200);
  *(u8 *)(a1 + 212) = 0;
  return a1;
}

int  ConstructDisplayContainerB(int a1)
{
  ConstructDisplayObject(a1);
  *(u32 *)a1 = 0x20c085cu;
  target_0200fee4(a1 + 200);
  *(u8 *)(a1 + 212) = 0;
  return a1;
}

void ClearWordTriple_0200fee4(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u32 *)(arg0 + 4u) = 0u;
    *(volatile u32 *)(arg0 + 8u) = 0u;
}

void GetVectorElementPtr(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u32 *)arg1;
    u32 v1 = *(volatile u32 *)(arg1 + 4u);
    *(volatile u32 *)arg0 = (v0 + (v1 << 2));
}

u32 GetVectorLastElementPtr(u32 arg0)
{
    u32 v0 = *(volatile u32 *)(arg0 + 4u);
    *(volatile u32 *)arg0 = (v0 - 4u);
    return (v0 - 4u);
}
