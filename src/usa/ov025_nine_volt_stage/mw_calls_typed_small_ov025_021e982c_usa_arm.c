/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpritePosition_021e982c ov025_021e982c_usa_call
#define NineVoltStage_ShowScore ov025_021ead8c_usa_call
#define NineVoltStage_OnPlay ov025_021eb0e8_usa_call
#define NineVoltStage_UpdateGameOver ov025_021ee6dc_usa_call
#define NineVoltStage_WhilePaused ov025_021efcb8_usa_call
#define NineVoltStage_OnResume ov025_021efcbc_usa_call
#define DoNothing_021efcc0 ov025_021efcc0_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define UpdateSpriteImageMatrix target_0200a90c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVram();
extern int FillTilemapRange();
extern int UpdateSpriteImageMatrix();
extern int SetControlVisibility();

void SetSpritePosition_021e982c(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

void NineVoltStage_ShowScore(void)
{
}

int  NineVoltStage_OnPlay(int a1)
{
  QueueCanvasToVram(a1 + 271132, 22, 0);
  QueueCanvasToVram(a1 + 271132, 38, 0);
  FillTilemapRange(0x21a0af8u, 0);
  return FillTilemapRange(0x21a0b48u, 0);
}

int  NineVoltStage_UpdateGameOver(int a1, int a2)
{
  if ( a2 >> 12 >= 21 )
    SetControlVisibility(a1 + 0x438dcu, 1);
  return UpdateSpriteImageMatrix(a1 + 0x439a4u);
}

void NineVoltStage_WhilePaused(void)
{
}

void NineVoltStage_OnResume(void)
{
}

void DoNothing_021efcc0(void)
{
}
