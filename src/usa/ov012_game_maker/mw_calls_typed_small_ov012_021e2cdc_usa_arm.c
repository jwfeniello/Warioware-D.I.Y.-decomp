/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectCreationModeTabAndPositionControls ov012_021e2cdc_usa_call
#define SelectCreationModeTabAndLayoutPanels ov012_021e2d40_usa_call
#define ReturnToMakerImportObjectPicker ov012_021e5190_usa_call
#define UpdateIfGlobalSet ov012_021e6ae4_usa_call
#define SetBgLayersVisibility_021e9d74 ov012_021e9d74_usa_call
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define DrawCreationModeBackgrounds target_021e787c
#define ChooseMakerItemIcon target_021e7b80
#define RefreshMakerPartButtons target_021e7c8c
#define UpdateMakerHelpText target_021e9b10
#define SetControlVisibility target_0200ea20
#define SetMotionReverse target_0200ee2c
#define OpenMakerImportObjectPicker target_021e45a8
#define ShowMakerItemIcon target_021e7c48
#define PositionAssemblyCursor target_021e9280
#define LayoutMakerInfoTab target_021e9324
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int SetControlVisibility();
extern int SetMotionReverse();
extern int NNS_SndPlayerStopSeqByPlayerNo();
extern int OpenMakerImportObjectPicker();
extern int DrawCreationModeBackgrounds();
extern int ChooseMakerItemIcon();
extern int ShowMakerItemIcon();
extern int RefreshMakerPartButtons();
extern int PositionAssemblyCursor();
extern int LayoutMakerInfoTab();
extern int UpdateMakerHelpText();

int  SelectCreationModeTabAndPositionControls(int result, int a2)
{
  int v2;
  int v3;

  v2 = *(unsigned char *)(a2 + 188);
  v3 = result;
  if ( *(u32 *)0x21a2ca4u != v2 )
  {
    *(u32 *)0x21a2ca4u = v2;
    PlaySoundEffect(result + 10332, 14);
    DrawCreationModeBackgrounds(v3);
    RefreshMakerPartButtons(v3);
    PositionAssemblyCursor(v3, 0);
    ChooseMakerItemIcon(v3);
    return UpdateMakerHelpText(v3);
  }
  return result;
}

int  SelectCreationModeTabAndLayoutPanels(int result, int a2)
{
  int v2;
  int v3;

  v2 = *(unsigned char *)(a2 + 188);
  v3 = result;
  if ( *(u32 *)0x21a2bd4u != v2 )
  {
    *(u32 *)0x21a2bd4u = v2;
    PlaySoundEffect(result + 10332, 14);
    DrawCreationModeBackgrounds(v3);
    RefreshMakerPartButtons(v3);
    LayoutMakerInfoTab(v3, 0);
    ChooseMakerItemIcon(v3);
    return UpdateMakerHelpText(v3);
  }
  return result;
}

int  ReturnToMakerImportObjectPicker(int a1)
{
  *(u8 *)(a1 + 88) &= ~0x80u;
  SetControlVisibility(a1 + 25548, 0);
  OpenMakerImportObjectPicker(a1);
  return SetMotionReverse(a1 + 53340, 0);
}

int  UpdateIfGlobalSet(int result)
{
  if ( *(u32 *)0x21a2cb4u != 0 )
    return ShowMakerItemIcon(result);
  return result;
}

int  SetBgLayersVisibility_021e9d74(int a1, int a2)
{
  int i;

  for ( i = 0; i < 4; ++i )
    NNS_SndPlayerStopSeqByPlayerNo(i + 11, a2);
  return NNS_SndPlayerStopSeqByPlayerNo(15, a2);
}
