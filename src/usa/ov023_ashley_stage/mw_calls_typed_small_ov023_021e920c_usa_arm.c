/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpritePosition_021e920c ov023_021e920c_usa_call
#define AshleyStage_UpdateRoundStart ov023_021ea1d4_usa_call
#define AshleyStage_OnScoreScreen ov023_021ecbd0_usa_call
#define AshleyStage_UpdateScoreScreen ov023_021ecc04_usa_call
#define AshleyStage_WhilePaused ov023_021edfc8_usa_call
#define AshleyStage_OnResume ov023_021edfcc_usa_call
#define DoNothing_021edfd0 ov023_021edfd0_usa_call
#define PlaySoundIfEnabled target_02005b84
#define SetControlVisibility target_0200ea20
#define ShowAshleyFigureStep target_021ed69c
#define ShowAshleySceneryStep target_021ed7c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundIfEnabled();
extern int SetControlVisibility();
extern int ShowAshleyFigureStep();
extern int ShowAshleySceneryStep();

void SetSpritePosition_021e920c(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  AshleyStage_UpdateRoundStart(int a1, int a2)
{
  int v2;

  v2 = a2 >> 12;
  ShowAshleySceneryStep(a1, a2 >> 12, (int *)0x21ee4c8u, 12);
  return ShowAshleyFigureStep(a1, v2, (int *)0x21ee708u, 13);
}

int  AshleyStage_OnScoreScreen(int a1)
{
  SetControlVisibility(a1 + 0x43d54u, 0);
  return PlaySoundIfEnabled(a1 + 266696, 0x1e6u);
}

void AshleyStage_UpdateScoreScreen(void)
{
}

void AshleyStage_WhilePaused(void)
{
}

void AshleyStage_OnResume(void)
{
}

void DoNothing_021edfd0(void)
{
}
