/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DoNothing_021df2dc ov020_021df2dc_usa_call
#define DoNothing_021df2e0 ov020_021df2e0_usa_call
#define DoNothing_021df2e4 ov020_021df2e4_usa_call
#define DoNothing_021df2e8 ov020_021df2e8_usa_call
#define DoNothing_021df2ec ov020_021df2ec_usa_call
#define DoNothing_021df2f0 ov020_021df2f0_usa_call
#define DoNothing_021df2f4 ov020_021df2f4_usa_call
#define SetSceneTimerFields ov020_021e089c_usa_call
#define PressPauseButton ov020_021e0a30_usa_call
#define ResumePlay ov020_021e0ab8_usa_call
#define DoNothing_021e197c ov020_021e197c_usa_call
#define IsPlayedGameWon ov020_021e42cc_usa_call
#define SetTrackTempoAndPitch ov020_021e42ec_usa_call
#define DoNothing_021e45a4 ov020_021e45a4_usa_call
#define DoNothing_021e45a8 ov020_021e45a8_usa_call
#define ResetRecordBuffer_021e4de0 ov020_021e4de0_usa
#define ResetRecordBuffer_021e4e04 ov020_021e4e04_usa_call
#define _s32_div_f target_020b3f68
#define TogglePlayPause target_021e4354
#define SetSpriteAnimationIndex target_0200aa2c
#define ClearMotion target_0200d814
#define NNS_SndPlayerSetTrackPitch target_0208c3b0
#define NNS_SndPlayerSetTempoRatio target_0208c3f0
#define IsSceneVariantSoundEnabled target_021e428c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetSpriteAnimationIndex();
extern int ClearMotion();
extern int NNS_SndPlayerSetTrackPitch();
extern int NNS_SndPlayerSetTempoRatio();
extern int _s32_div_f();
extern int IsSceneVariantSoundEnabled();
extern int TogglePlayPause();

void DoNothing_021df2dc(void)
{
}

void DoNothing_021df2e0(void)
{
}

void DoNothing_021df2e4(void)
{
}

void DoNothing_021df2e8(void)
{
}

void DoNothing_021df2ec(void)
{
}

void DoNothing_021df2f0(void)
{
}

void DoNothing_021df2f4(void)
{
}

void SetSceneTimerFields(u32 arg0, u32 arg1)
{
    *(volatile u32 *)(arg0 + 0x3cu) = arg1;
    *(volatile u32 *)(arg0 + 0x10u) = arg1;
}

int  PressPauseButton(int a1)
{
  SetSpriteAnimationIndex(a1 + 54460, 14);
  return TogglePlayPause(a1);
}

int  ResumePlay(int a1, int a2)
{
  *(u8 *)(a1 + 88) &= ~0x80u;
  ClearMotion(a2 + 36);
  return TogglePlayPause(a1);
}

void DoNothing_021e197c(void)
{
}

int  IsPlayedGameWon(int a1)
{
  if ( IsSceneVariantSoundEnabled() )
    return *(unsigned char *)(a1 + 54912);
  else
    return 1;
}

void  SetTrackTempoAndPitch(int a1, int a2)
{
  unsigned short v3;
  int v4;

  if ( a2 != 0 )
  {
    v3 = _s32_div_f(*(u32 *)0x20c0b70u << 8, 120);
    NNS_SndPlayerSetTempoRatio(a2, v3);
    v4 = _s32_div_f(384 * *(u32 *)0x20c0b70u, 120);
    NNS_SndPlayerSetTrackPitch(a2, 0xffffu, (v4 - 384) & 0xFFFFFFC0);
  }
}

void DoNothing_021e45a4(void)
{
}

void DoNothing_021e45a8(void)
{
}

void ResetRecordBuffer_021e4de0(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u8 *)(arg0 + 4u) = 0u;
    *(volatile u8 *)(arg0 + 5u) = 0u;
    *(volatile u8 *)(arg0 + 6u) = 0u;
    *(volatile u32 *)(arg0 + 0x408u) = 0u;
    *(volatile u32 *)(arg0 + 0x80cu) = 0u;
    *(volatile u32 *)(arg0 + 0x810u) = 0u;
}

void ResetRecordBuffer_021e4e04(u32 arg0)
{
    *(volatile u32 *)arg0 = 0u;
    *(volatile u8 *)(arg0 + 4u) = 0u;
    *(volatile u8 *)(arg0 + 5u) = 0u;
    *(volatile u8 *)(arg0 + 6u) = 0u;
    *(volatile u32 *)(arg0 + 0x408u) = 0u;
    *(volatile u32 *)(arg0 + 0x80cu) = 0u;
    *(volatile u32 *)(arg0 + 0x810u) = 0u;
}
