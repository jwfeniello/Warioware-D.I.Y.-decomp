/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AshleyStage_UpdateSpeedUp ov023_021eb4c0_usa_call
#define SetAnimationIfChanged target_0200aa6c
#define ShowAshleyFigureStep target_021ed69c
#define ShowAshleySceneryStep target_021ed7c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetAnimationIfChanged();
extern int ShowAshleyFigureStep();
extern int ShowAshleySceneryStep();

int  AshleyStage_UpdateSpeedUp(int a1, int a2)
{
  int v2;
  int i;
  int j;
  int result;
  int v7;
  int v8;

  v2 = a2 >> 12;
  for ( i = a2 >> 12; i > 60; i -= 60 )
    ;
  ShowAshleySceneryStep(a1, i, (int *)0x21ee1d4u, 6);
  for ( j = v2; j > 64; j -= 60 )
    ;
  result = ShowAshleyFigureStep(a1, j, (int *)0x21ee708u, 13);
  if ( v2 > 18 )
  {
    v7 = 0x44ea8u;
    v8 = 0x44ea8u + 180;
    *(u16 *)(a1 + 0x44ea8u) = 209;
    *(u16 *)(a1 + v7 + 2) = 112;
    return SetAnimationIfChanged(a1 + v8, 13);
  }
  return result;
}
