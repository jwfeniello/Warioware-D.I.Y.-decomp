/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SwitchComicHomeTab ov014_021dfd78_usa_call
#define DeleteComicPanelAndRefresh ov014_021e0750_usa_call
#define SelectComicPanel ov014_021e0ab0_usa_call
#define DoNothing_021e0ae4 ov014_021e0ae4_usa_call
#define SelectImportPanel ov014_021e0c90_usa_call
#define ShowComicHomeControls ov014_021e1390_usa_call
#define HideComicHomeControls ov014_021e180c_usa_call
#define CountFreeComicPanels ov014_021e25a4_usa_call
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define ShowComicHomeTab target_021e18a8
#define ChooseComicPanel target_021e1c78
#define LoadComicHomeTabBackground target_021e1994
#define ShowComicTabControls target_021e1a10
#define DrawComicPanelThumbnails target_021e1f4c
#define IsComicPanelUsed target_021e2330
#define DeleteComicPanel target_021e2554
#define IsComicPanelLocked target_021e25fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int PlaySoundEffect();
extern int SetControlVisibility();
extern int ShowComicHomeTab();
extern int LoadComicHomeTabBackground();
extern int ShowComicTabControls();
extern int ChooseComicPanel();
extern int DrawComicPanelThumbnails();
extern int IsComicPanelUsed();
extern int DeleteComicPanel();
extern int IsComicPanelLocked();

int  SwitchComicHomeTab(int a1)
{
  PlaySoundEffect(a1 + 288, 13);
  *(u32 *)0x21a2c10u = *(short *)(a1 + 9986);
  return ShowComicHomeTab(a1);
}

int  DeleteComicPanelAndRefresh(int a1)
{
  DeleteComicPanel(a1, *(u32 *)0x21a2c28u);
  ShowComicHomeTab(a1);
  DrawComicPanelThumbnails(a1);
  return PlaySoundEffect(a1 + 288, 36);
}

int  SelectComicPanel(int result, int a2)
{
  int v2;
  int v3;

  v2 = *(unsigned char *)(a2 + 188);
  v3 = result;
  if ( *(u32 *)0x21a2c28u != v2 )
  {
    ChooseComicPanel(result, v2);
    return PlaySoundEffect(v3 + 288, 14);
  }
  return result;
}

void DoNothing_021e0ae4(void)
{
}

int  SelectImportPanel(int result, int a2)
{
  int v2;
  int v3;

  v2 = result;
  v3 = *(unsigned char *)(a2 + 188);
  if ( *(unsigned char *)(result + 23488) != v3 )
  {
    ChooseComicPanel(result, v3);
    return PlaySoundEffect(v2 + 288, 14);
  }
  return result;
}

int  ShowComicHomeControls(int a1)
{
  SetControlVisibility(a1 + 29464, 0);
  LoadComicHomeTabBackground(a1);
  ShowComicTabControls(a1);
  SetControlVisibility(a1 + 9772, 1);
  return SetControlVisibility(a1 + 10748, 1);
}

int  HideComicHomeControls(int a1)
{
  SetControlVisibility(a1 + 9772, 0);
  SetControlVisibility(a1 + 10748, 0);
  SetControlVisibility(a1 + 12436, 0);
  SetControlVisibility(a1 + 13388, 0);
  SetControlVisibility(a1 + 14708, 0);
  SetControlVisibility(a1 + 15660, 0);
  SetControlVisibility(a1 + 19188, 0);
  SetControlVisibility(a1 + 20140, 0);
  return SetControlVisibility(a1 + 29464, 0);
}

int  CountFreeComicPanels(int a1)
{
  int v1;
  int v2;
  int i;

  v1 = 0;
  v2 = 0x21b5d24u;
  for ( i = 0; i < 4; ++i )
  {
    if ( IsComicPanelLocked(a1, i) == 0 && !IsComicPanelUsed(a1, v2, i) )
      ++v1;
  }
  return v1;
}
