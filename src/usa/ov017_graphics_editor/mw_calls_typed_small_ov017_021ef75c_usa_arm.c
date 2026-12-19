/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsSelectionView ov017_021ef75c_usa_call
#define GetFrameData ov017_021f1290_usa_body
#define ResetGraphicsFrameAnim ov017_021f34a4_usa_call
#define HideRestrictedGraphicsControls ov017_021f44c8_usa_call
#define GetZoomLevelIndex ov017_021f5e64_usa_body
#define GetFrameTileDataPtr ov017_021f5f54_usa_body
#define RefreshAnimationControls ov017_021f75cc_usa_call
#define ShowControlAndClearFlag ov017_021f76b4_usa_call
#define ResetAndPlayAnimation_021f8c04 ov017_021f8c04_usa_call
#define ResetCounterDisplay ov017_021f8e78_usa_call
#define UpdateControlsAndShow ov017_021f9df0_usa_call
#define ShowCounterDisplayAt20 ov017_021fa66c_usa_call
#define ClampS16_021faa54 ov017_021faa54_usa_call
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define JumpObjectMotionToEnd target_0200e360
#define SetMotionReverse target_0200ee2c
#define UpdateAnimationCostDisplay target_021ff0c4
#define PlaySoundEffect target_02005ba4
#define RefreshGraphicsCanvasControls target_021ef030
#define ShowGraphicsMainModeControls target_021ef5c4
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define IsGraphicsEditLocked target_021f5f7c
#define InitGraphicsObjectMenuScene target_021f76dc
#define ResetObjectFrameEditor target_021f8b90
#define ShowSourceObjectNameLabel target_021fe008
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int SetSpriteAnimationIndex();
extern int JumpObjectMotionToEnd();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int RefreshGraphicsCanvasControls();
extern int ShowGraphicsMainModeControls();
extern int ClampCanvasScrollAndUpdateArrows();
extern int IsGraphicsEditLocked();
extern int InitGraphicsObjectMenuScene();
extern int ResetObjectFrameEditor();
extern int ShowSourceObjectNameLabel();
extern int UpdateAnimationCostDisplay();

int  RefreshGraphicsSelectionView(u8 *a1)
{
  if ( a1[118172] != 0 )
    ShowGraphicsMainModeControls(a1);
  else
    RefreshGraphicsCanvasControls((int)a1);
  return ClampCanvasScrollAndUpdateArrows(a1);
}

int  GetFrameData(int a1, int a2)
{
  return *(u32 *)(*(u32 *)a1 + 8) + 8 + a2 * *(unsigned short *)(*(u32 *)(*(u32 *)a1 + 8) + 2);
}

int  ResetGraphicsFrameAnim(int a1)
{
  SetSpriteAnimationIndex(a1 + 46048, 211);
  *(u8 *)(a1 + 118175) = 0;
  *(u8 *)(a1 + 118180) = 0;
  return a1 + 114688;
}

int  HideRestrictedGraphicsControls(int a1)
{
  int result;

  result = IsGraphicsEditLocked(a1);
  if ( result != 0 )
  {
    SetControlVisibility(a1 + 11148, 0);
    SetControlVisibility(a1 + 25932, 0);
    SetControlVisibility(a1 + 45848, 0);
    SetControlVisibility(a1 + 43640, 0);
    SetControlVisibility(a1 + 44008, 0);
    SetControlVisibility(a1 + 44376, 0);
    SetControlVisibility(a1 + 38488, 0);
    SetControlVisibility(a1 + 50480, 0);
    SetControlVisibility(a1 + 50848, 0);
    SetControlVisibility(a1 + 51216, 0);
    SetControlVisibility(a1 + 51952, 0);
    SetControlVisibility(a1 + 31372, 0);
    SetSpriteAnimationIndex(a1 + 55680, -1);
    SetControlVisibility(a1 + 57320, 0);
    SetControlVisibility(a1 + 56584, 0);
    SetControlVisibility(a1 + 56952, 0);
    return SetControlVisibility(a1 + 57688, 0);
  }
  return result;
}

int  GetZoomLevelIndex(int a1)
{
  int v1;

  v1 = *(u32 *)(a1 + 122244);
  switch ( v1 )
  {
    case 2:
      return 1;
    case 4:
      return 2;
    case 8:
      return 3;
    case 16:
      return 4;
    default:
      return 0;
  }
}

int  GetFrameTileDataPtr(int a1, int a2)
{
  int v2;
  int v3;
  int v4;

  v2 = *(unsigned char *)(a1 + 118173);
  v3 = a1 + 0x2000;
  if ( v2 != 0 )
    v4 = *(u32 *)(v3 + 1312) + (a2 << 11);
  else
    v4 = *(u32 *)(v3 + 1308) + (a2 << 7);
  return v4 + 4;
}

int  RefreshAnimationControls(int a1)
{
  *(u32 *)0x21a2c68u = 1;
  InitGraphicsObjectMenuScene(a1);
  JumpObjectMotionToEnd(a1 + 37272);
  return JumpObjectMotionToEnd(a1 + 37640);
}

int  ShowControlAndClearFlag(int a1)
{
  SetMotionReverse(a1 + 39328, 1);
  *(u8 *)(a1 + 9413) = 0;
  return a1 + 0x2000;
}

int  ResetAndPlayAnimation_021f8c04(int a1)
{
  ResetObjectFrameEditor(a1);
  return PlaySoundEffect(a1 + 9832, 35);
}

int  ResetCounterDisplay(int a1)
{
  return UpdateAnimationCostDisplay(a1, 0, 0, 1, 0);
}

int  UpdateControlsAndShow(int a1)
{
  ShowSourceObjectNameLabel(a1);
  return SetMotionReverse(a1 + 39696, 1);
}

int  ShowCounterDisplayAt20(int a1)
{
  return UpdateAnimationCostDisplay(a1, 20, 0, 1, 1);
}

short * ClampS16_021faa54(short *result, int a2, int a3)
{
  if ( *result < a2 )
    *result = a2;
  if ( *result > a3 )
    *result = a3;
  return result;
}
