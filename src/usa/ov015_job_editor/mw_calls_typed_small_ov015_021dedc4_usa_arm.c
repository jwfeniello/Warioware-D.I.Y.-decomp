/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSpritePosition_021dedc4 ov015_021dedc4_usa_call
#define ReenterJobEditor ov015_021dedf0_usa_call
#define SwitchJobEditorTab ov015_021dfb78_usa_call
#define LoadScreenTilemapAndShowControls ov015_021e05a0_usa_call
#define LoadScreenTilemapAndShowControlsAlt ov015_021e06c4_usa_call
#define SetControlVisibility target_0200ea20
#define SetRomDirectory target_0200136c
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define ShowJobEditorTab target_021dfb9c
#define PlaySoundEffect target_02005ba4
#define JumpObjectMotionToStart target_0200e47c
#define SetUpJobEditorScreens target_021dee74
#define DrawJobPartPreview target_021e1088
#define RefreshJobPartIcons target_021e13f8
#define RestoreJobPartIfEmpty target_021e17d4
#define DrawJobPartWithLayers target_021e1860
#define UpdateJobDeleteButton target_021e1954
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetRomDirectory();
extern int PlaySoundEffect();
extern int LoadTileResourceAt();
extern int LoadScreenTilemap();
extern int JumpObjectMotionToStart();
extern int SetControlVisibility();
extern int SetUpJobEditorScreens();
extern int ShowJobEditorTab();
extern int DrawJobPartPreview();
extern int RefreshJobPartIcons();
extern int RestoreJobPartIfEmpty();
extern int DrawJobPartWithLayers();
extern int UpdateJobDeleteButton();

void SetSpritePosition_021dedc4(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u16 *)(arg0 + 0x14u) = arg1;
    *(volatile u16 *)(arg0 + 0x16u) = arg2;
}

int  ReenterJobEditor(int a1)
{
  int i;
  int j;
  int result;

  SetUpJobEditorScreens(a1);
  ShowJobEditorTab(a1);
  JumpObjectMotionToStart(a1 + 78804);
  if ( *(u32 *)(*(u32 *)(a1 + 16) + 116) == 11 )
  {
    for ( i = 0; i < 5; ++i )
      RestoreJobPartIfEmpty(a1, i);
    RefreshJobPartIcons(a1);
    DrawJobPartPreview(a1);
    UpdateJobDeleteButton(a1);
  }
  for ( j = 0; j < 5; ++j )
    result = DrawJobPartWithLayers(a1, j);
  return result;
}

int  SwitchJobEditorTab(int a1)
{
  PlaySoundEffect(a1 + 75180, 13);
  return ShowJobEditorTab(a1);
}

int  LoadScreenTilemapAndShowControls(int a1)
{
  SetControlVisibility(a1 + 91220, 0);
  SetRomDirectory(0x21e3ac4u);
  LoadScreenTilemap(0x21a0ad0u, 0x21e3b00u, 0, 0);
  LoadTileResourceAt(0x21a0ad0u, 0, a1 + 75120 + 20 * *(u32 *)0x21a2c30u);
  SetControlVisibility(a1 + 75188, 1);
  SetControlVisibility(a1 + 76164, 1);
  SetControlVisibility(a1 + 87916, 1);
  return SetControlVisibility(a1 + 88868, 1);
}

int  LoadScreenTilemapAndShowControlsAlt(int a1)
{
  SetControlVisibility(a1 + 91220, 0);
  SetRomDirectory(0x21e3ac4u);
  LoadScreenTilemap(0x21a0ad0u, 0x21e3b00u, 0, 0);
  LoadTileResourceAt(0x21a0ad0u, 0, a1 + 75120 + 20 * *(u32 *)0x21a2c30u);
  SetControlVisibility(a1 + 75188, 1);
  SetControlVisibility(a1 + 76164, 1);
  SetControlVisibility(a1 + 87916, 1);
  return SetControlVisibility(a1 + 88868, 1);
}
