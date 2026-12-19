/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov021 ov021_021e9458_usa_call
#define MonaStage_ShowScore ov021_021e9668_usa_call
#define MonaStage_OnPlay ov021_021e9848_usa_call
#define MonaStage_UpdateSpeedUp ov021_021eaa80_usa_call
#define MonaStage_UpdateBoss ov021_021eab28_usa_call
#define MonaStage_UpdateScoreScreen ov021_021eb830_usa_call
#define MonaStage_WhilePaused ov021_021ed290_usa_call
#define MonaStage_OnResume ov021_021ed294_usa_call
#define DoNothing_021ed298 ov021_021ed298_usa_call
#define QueueCanvasToVram target_01ff87cc
#define FillTilemapRange target_02008e20
#define _s32_div_f target_020b3f68
#define MonaStage_SlideBannerOut target_021ece3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVram();
extern int FillTilemapRange();
extern int _s32_div_f();
extern int MonaStage_SlideBannerOut();

void SetStageSpritePosition_ov021(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

void MonaStage_ShowScore(void)
{
}

int  MonaStage_OnPlay(int a1)
{
  QueueCanvasToVram(a1 + 271308, 22, 0);
  QueueCanvasToVram(a1 + 271308, 38, 0);
  FillTilemapRange(0x21a0af8u, 0);
  return FillTilemapRange(0x21a0b48u, 0);
}

int  MonaStage_UpdateSpeedUp(int a1, int a2)
{
  int result;
  int v4;

  result = *(unsigned char *)(a1 + 287132);
  v4 = a2 >> 12;
  if ( result == 0 )
  {
    result = 240 - _s32_div_f(2880, *(u32 *)0x20c0b70u);
    if ( v4 >= result )
      return MonaStage_SlideBannerOut(a1);
  }
  return result;
}

int  MonaStage_UpdateBoss(int a1, int a2)
{
  int result;
  int v4;

  result = *(unsigned char *)(a1 + 287132);
  v4 = a2 >> 12;
  if ( result == 0 )
  {
    result = 240 - _s32_div_f(2880, *(u32 *)0x20c0b70u);
    if ( v4 >= result )
      return MonaStage_SlideBannerOut(a1);
  }
  return result;
}

void MonaStage_UpdateScoreScreen(void)
{
}

void MonaStage_WhilePaused(void)
{
}

void MonaStage_OnResume(void)
{
}

void DoNothing_021ed298(void)
{
}
