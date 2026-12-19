/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStageSpritePosition_ov022 ov022_021e8ae4_usa_call
#define JimmyTStage_ShowScore ov022_021e9bd8_usa_call
#define JimmyTStage_OnPlay ov022_021e9c8c_usa_call
#define JimmyTStage_OnTimeUp ov022_021e9d40_usa_call
#define JimmyTStage_OnResult ov022_021e9d44_usa_call
#define JimmyTStage_OnGameOver ov022_021eacf4_usa_call
#define JimmyTStage_OnScoreScreen ov022_021eada4_usa_call
#define JimmyTStage_WhilePaused ov022_021eb4cc_usa_call
#define JimmyTStage_OnResume ov022_021eb4d0_usa_call
#define JimmyTStage_OnPause ov022_021eb4d4_usa_call
#define QueueCanvasToVram target_01ff87cc
#define PlaySoundIfEnabled target_02005b84
#define FillTilemapRange target_02008e20
#define SetControlVisibility target_0200ea20
#define JimmyTStage_SlideBanner target_021eb36c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int QueueCanvasToVram();
extern int PlaySoundIfEnabled();
extern int FillTilemapRange();
extern int SetControlVisibility();
extern int JimmyTStage_SlideBanner();

void SetStageSpritePosition_ov022(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

void JimmyTStage_ShowScore(void)
{
}

int  JimmyTStage_OnPlay(int a1)
{
  QueueCanvasToVram(a1 + 0x424c4u, 22, 0);
  return FillTilemapRange(0x21a0af8u, 0);
}

void JimmyTStage_OnTimeUp(void)
{
}

void JimmyTStage_OnResult(void)
{
}

int  JimmyTStage_OnGameOver(int a1)
{
  SetControlVisibility(a1 + 9988, 1);
  JimmyTStage_SlideBanner(a1, 5);
  return PlaySoundIfEnabled(a1 + 266696, 0x1bau);
}

void JimmyTStage_OnScoreScreen(void)
{
}

void JimmyTStage_WhilePaused(void)
{
}

void JimmyTStage_OnResume(void)
{
}

void JimmyTStage_OnPause(void)
{
}
