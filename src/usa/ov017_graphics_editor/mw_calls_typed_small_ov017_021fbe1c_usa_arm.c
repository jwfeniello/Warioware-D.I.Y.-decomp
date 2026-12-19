/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReopenObjectNameEditor ov017_021fbe1c_usa_call
#define ShowGraphicsFrameEditorPanel_021fd698 ov017_021fd698_usa_call
#define LoadAnimationSourceScreen ov017_021fe200_usa_call
#define LoadGraphicsHelpScreen_Restore ov017_021fe24c_usa_call
#define LoadGraphicsHelpScreen_Show ov017_021fe2b8_usa_call
#define RefreshObjectAnimationSelector_021fe400 ov017_021fe400_usa_call
#define OpenAnimationSourcePanel ov017_021fe98c_usa_call
#define SetObjectNameLabelsActive ov017_021fefa4_usa_body
#define SetObjectAnimationControlsVisibility_021ff690 ov017_021ff690_usa_call
#define SetControlVisibility target_0200ea20
#define FillTilemapRange target_02008e20
#define SetRomDirectory target_0200136c
#define LoadScreenTilemap target_02009380
#define ClearTopScreenTilemap target_02038c68
#define JumpObjectMotionForward target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define MoveDisplayObjectTo target_0200f084
#define IsObjectAnimationEditLocked target_021ff7f0
#define SetSpriteAnimationIndex target_0200aa2c
#define GetMessageString target_0200c3cc
#define PlaceDisplayObject target_0200ef44
#define SetEntryAnimation target_02011960
#define SetHelpText target_020176c4
#define SetUpObjectNameEditor target_021fbd7c
#define ShowFramePromptText_021fdc40 target_021fdc40
#define UpdateObjectMenuButtons target_021fe5a8
#define SetFrameEditorAnimation target_021fefd0
#define IsObjectEditLocked target_021ff7a4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetRomDirectory();
extern int FillTilemapRange();
extern int LoadScreenTilemap();
extern int SetSpriteAnimationIndex();
extern int GetMessageString();
extern int JumpObjectMotionForward();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int PlaceDisplayObject();
extern int MoveDisplayObjectTo();
extern int SetEntryAnimation();
extern int SetHelpText();
extern int ClearTopScreenTilemap();
extern int SetUpObjectNameEditor();
extern int ShowFramePromptText_021fdc40();
extern int target_021fe2b8();
extern int UpdateObjectMenuButtons();
extern int SetFrameEditorAnimation();
extern int target_021ff690();
extern int IsObjectEditLocked();
extern int IsObjectAnimationEditLocked();

int  ReopenObjectNameEditor(int a1)
{
  SetUpObjectNameEditor(a1);
  JumpObjectMotionForward(a1 + 108920);
  return SetMotionReverse(a1 + 108920, 1);
}

int  ShowGraphicsFrameEditorPanel_021fd698(int a1)
{
  int v2;

  ShowFramePromptText_021fdc40();
  target_021fe2b8(a1);
  SetFrameEditorAnimation(a1, 1, 0);
  SetSpriteAnimationIndex(a1 + 49936, 162);
  SetControlVisibility(a1 + 64472, 1);
  SetControlVisibility(a1 + 9848, 0);
  SetControlVisibility(a1 + 13744, 0);
  SetControlVisibility(a1 + 26472, 0);
  SetControlVisibility(a1 + 35368, 0);
  SetControlVisibility(a1 + 32576, 0);
  SetControlVisibility(a1 + 39696, 0);
  SetControlVisibility(a1 + 40648, 1);
  SetControlVisibility(a1 + 41600, 1);
  SetControlVisibility(a1 + 43288, *(u32 *)0x21a2c68u != 0);
  SetControlVisibility(a1 + 44976, *(u32 *)0x21a2c68u != 0);
  SetControlVisibility(a1 + 50104, 0);
  SetControlVisibility(a1 + 61488, *(u32 *)0x21a2c68u == 0);
  v2 = GetMessageString(0x21a2760u, 0x110005u);
  return SetHelpText(a1 + 8932, v2);
}

int  LoadAnimationSourceScreen(int a1)
{
  SetRomDirectory(0x2206ca4u);
  LoadScreenTilemap(0x21a0ad0u, 0x2206db8u, 0, 0);
  FillTilemapRange(0x21a0b0cu, 0);
  return ClearTopScreenTilemap(a1);
}

int  LoadGraphicsHelpScreen_Restore(int a1)
{
  SetRomDirectory(0x2206ca4u);
  LoadScreenTilemap(0x21a0ad0u, 0x2206dc4u, 0, 0);
  FillTilemapRange(0x21a0b0cu, 0);
  FillTilemapRange(0x21a0b20u, 0);
  FillTilemapRange(0x21a0b5cu, 0);
  return ClearTopScreenTilemap(a1);
}

int  LoadGraphicsHelpScreen_Show(int a1)
{
  SetRomDirectory(0x2206ca4u);
  LoadScreenTilemap(0x21a0ad0u, 0x2206dd4u, 0, 0);
  FillTilemapRange(0x21a0b0cu, 0);
  FillTilemapRange(0x21a0b20u, 0);
  FillTilemapRange(0x21a0b5cu, 0);
  return ClearTopScreenTilemap(a1);
}

int  RefreshObjectAnimationSelector_021fe400(int a1)
{
  int v2;

  SetControlVisibility(a1 + 64472, 0);
  SetControlVisibility(a1 + 9848, 1);
  SetControlVisibility(a1 + 13744, 1);
  MoveDisplayObjectTo(a1 + 13744, 0, 0, 8, 4);
  SetControlVisibility(a1 + 26472, 0);
  SetControlVisibility(a1 + 35368, 0);
  SetControlVisibility(a1 + 32576, 0);
  SetControlVisibility(a1 + 36688, 1);
  SetControlVisibility(a1 + 39112, 1);
  SetControlVisibility(a1 + 39696, 1);
  SetControlVisibility(a1 + 43288, 1);
  SetControlVisibility(a1 + 50104, 0);
  SetControlVisibility(a1 + 61488, 0);
  v2 = IsObjectAnimationEditLocked(a1, *(u32 *)0x21a2c64u, *(u32 *)(a1 + 64464));
  SetEntryAnimation(a1 + 10432, v2, 0);
  SetControlVisibility(a1 + 10800, 1);
  SetControlVisibility(a1 + 11168, 1);
  SetControlVisibility(a1 + 11536, 1);
  SetControlVisibility(a1 + 11904, 1);
  SetControlVisibility(a1 + 12272, 1);
  SetControlVisibility(a1 + 12640, 0);
  SetControlVisibility(a1 + 13008, 0);
  SetControlVisibility(a1 + 13376, 0);
  UpdateObjectMenuButtons(a1);
  return target_021ff690(a1);
}

int  OpenAnimationSourcePanel(int a1)
{
  PlaceDisplayObject(a1 + 39696, 0, 0);
  MoveDisplayObjectTo(a1 + 39696, 72, 0, 8, 4);
  JumpObjectMotionForward(a1 + 39696);
  return SetMotionReverse(a1 + 39696, 1);
}

u32 SetObjectNameLabelsActive(u32 arg0, u32 arg1)
{
    u32 v0 = *(volatile u8 *)((arg0 + 0x9000u) + 0x1c4u);
    *(volatile u8 *)((arg0 + 0x9000u) + 0x1c4u) = ((v0 & ~1u) | (arg1 & 1u));
    u32 v2 = *(volatile u8 *)((arg0 + 0x9000u) + 0x334u);
    *(volatile u8 *)((arg0 + 0x9000u) + 0x334u) = ((v2 & ~1u) | (arg1 & 1u));
    return (arg0 + 0x9000u);
}

int  SetObjectAnimationControlsVisibility_021ff690(int a1)
{
  int result;

  if ( IsObjectEditLocked(a1, *(u32 *)0x21a2c64u) != 0
    || (result = IsObjectAnimationEditLocked(a1, *(u32 *)0x21a2c64u, *(u32 *)(a1 + 64464))) != 0 )
  {
    SetControlVisibility(a1 + 10800, 0);
    SetControlVisibility(a1 + 11168, 0);
    SetControlVisibility(a1 + 11536, 0);
    SetControlVisibility(a1 + 11904, 0);
    return SetControlVisibility(a1 + 12272, 0);
  }
  return result;
}
