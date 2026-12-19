/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MoveMotionIntoPosition main_0200ee98_usa_typed
#define SetSlideOutDown main_0200f53c_usa_typed
#define SetSlideOutDownAndPark main_0200f7ac_usa_typed
#define MovePositionIntoMotion main_0200ef04_usa_typed
#define StartAnimationSimple main_0200d730_usa_typed
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
#define ClearMotion target_0200d814
#define SetMotionOffset target_0200e560
#define PushAnimationKeyframe target_0200d7bc
#define SetSlideOutMotion target_0200f3f0
#define SetSlideOutAndParkMotion target_0200f6b4
/* NAMES END */
typedef unsigned int u32;
typedef unsigned short u16;

extern short GetAbsoluteX();
extern short GetAbsoluteY();
extern void PushAnimationKeyframe();
extern void ClearMotion();
extern void SetMotionOffset();
extern void SetSlideOutMotion();
extern void SetSlideOutAndParkMotion();

void  MoveMotionIntoPosition(void *a1)
{
  short v2; 

  v2 = GetAbsoluteY(a1);
  *((u16 *)a1 + 10) = GetAbsoluteX(a1);
  *((u16 *)a1 + 11) = v2;
  SetMotionOffset(a1, 0, 0);
  ClearMotion((char *)a1 + 36);
}

void  SetSlideOutDown(void *a1, int a2)
{
  SetSlideOutMotion(a1, 0, 0, 0, a2);
}

void  SetSlideOutDownAndPark(void *a1, int a2)
{
  SetSlideOutAndParkMotion(a1, 0, 0, 0, a2);
}

void  MovePositionIntoMotion(void *a1)
{
  short v2; 
  short v3; 

  v2 = GetAbsoluteX(a1);
  v3 = GetAbsoluteY(a1);
  SetMotionOffset(a1, v2, v3);
  *((u16 *)a1 + 10) = 0;
  *((u16 *)a1 + 11) = 0;
  ClearMotion((char *)a1 + 36);
}

void  StartAnimationSimple(int a1, int a2, int a3)
{
  PushAnimationKeyframe((void *)a1, a2, a3, 0, 0, 0, 1u, -1);
}

