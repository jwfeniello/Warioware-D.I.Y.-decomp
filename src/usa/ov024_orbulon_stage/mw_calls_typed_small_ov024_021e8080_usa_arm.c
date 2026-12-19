/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructActiveMessage ov024_021e8080_usa_call
#define OrbulonStage_OnPlay ov024_021ec67c_usa_call
#define OrbulonStage_OnResult ov024_021ec6fc_usa_body
#define OrbulonStage_UpdateScoreScreen ov024_021ee580_usa_call
#define SetOrbulonLoosePartY ov024_021ef748_usa_body
#define SetOrbulonBoosterAnimations ov024_021ef7e8_usa_call
#define OrbulonStage_WhilePaused ov024_021ef83c_usa_call
#define OrbulonStage_OnResume ov024_021ef840_usa_call
#define DoNothing_021ef844 ov024_021ef844_usa_call
#define SetAnimationIfChanged target_0200aa6c
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define ConstructDisplayContainer target_0200fe84
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVram();
extern int FillTilemapRange();
extern int SetAnimationIfChanged();
extern int ConstructDisplayContainer();

u32 * ConstructActiveMessage(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x20c07b4u;
  a1[54] = 0;
  return a1;
}

int  OrbulonStage_OnPlay(int a1)
{
  QueueCanvasToVram(a1 + 271148, 21, 0);
  QueueCanvasToVram(a1 + 271148, 37, 0);
  FillTilemapRange(0x21a0ae4u, 0);
  return FillTilemapRange(0x21a0b34u, 0);
}

int  OrbulonStage_OnResult(int a1)
{
  int result;

  result = a1 + 278528;
  *(u32 *)(result + 1888) = -1;
  *(u32 *)(result + 1892) = -1;
  return result;
}

void OrbulonStage_UpdateScoreScreen(void)
{
}

void SetOrbulonLoosePartY(u32 arg0, u32 arg1)
{
    *(volatile u16 *)(arg0 + 0x4333cu) = 0x80u;
    *(volatile u16 *)(arg0 + (0x4333cu + 2u)) = arg1;
    *(volatile u16 *)(arg0 + (0x4333cu + 0x170u)) = 0x80u;
    *(volatile u16 *)(arg0 + 0x434aeu) = (arg1 - 0x100u);
}

int  SetOrbulonBoosterAnimations(int a1, int a2, int a3)
{
  SetAnimationIfChanged(a1 + 276912, a3);
  SetAnimationIfChanged(a1 + 277280, a3);
  SetAnimationIfChanged(a1 + 277648, a2);
  return SetAnimationIfChanged(a1 + 278016, a2);
}

void OrbulonStage_WhilePaused(void)
{
}

void OrbulonStage_OnResume(void)
{
}

void DoNothing_021ef844(void)
{
}
