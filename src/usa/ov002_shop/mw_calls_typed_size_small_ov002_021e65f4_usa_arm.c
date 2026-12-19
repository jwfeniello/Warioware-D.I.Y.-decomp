/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateEntryScoreWidget ov002_021e65f4_usa_call
#define HasNonEmptyShopSlotEntry ov002_021e97a4_usa_call
#define PushShownMotionKeyframe target_0200d75c
#define ClearMotion target_0200d814
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PushShownMotionKeyframe();
extern int ClearMotion();

int  AnimateEntryScoreWidget(int a1, int a2, int a3)
{
  ClearMotion(a2 + 36);
  if ( a3 != 0 )
  {
    PushShownMotionKeyframe(a2 + 36, 0, -1, -64, 0, 4);
    return PushShownMotionKeyframe(a2 + 36, 8, -1, 0, 0, 0);
  }
  else
  {
    PushShownMotionKeyframe(a2 + 36, 0, -1, *(short *)(a2 + 56), 0, 2);
    return PushShownMotionKeyframe(a2 + 36, 8, -1, -64, 0, 0);
  }
}

int  HasNonEmptyShopSlotEntry(int a1, int a2)
{
  int v2;
  int i;

  v2 = 0x21a2d24u + 6 * a2;
  for ( i = 0; i < 3; ++i )
  {
    if ( *(u16 *)(v2 + 2 * i + 10904) != 0 )
      return 1;
  }
  return 0;
}
