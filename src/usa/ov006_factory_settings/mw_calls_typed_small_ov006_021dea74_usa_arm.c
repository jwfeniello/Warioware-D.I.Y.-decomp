/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitProfileSelectionScene ov006_021dea74_usa_call
#define SetProfileControlsVisibility ov006_021e0dd8_usa_call
#define SetControlVisibility target_0200ea20
#define StartSceneBase target_0203566c
#define InitFactoryDisplay target_021debac
#define ShowFactoryMenu target_021df47c
#define LoadFactorySettings target_021e1278
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int SetControlVisibility();
extern int StartSceneBase();
extern int InitFactoryDisplay();
extern int ShowFactoryMenu();
extern int LoadFactorySettings();

int  InitProfileSelectionScene(int a1)
{
  StartSceneBase();
  LoadFactorySettings(a1);
  InitFactoryDisplay(a1);
  return ShowFactoryMenu(a1, a1 + 9512);
}

int  SetProfileControlsVisibility(int a1)
{
  SetControlVisibility(a1 + 9512, 0);
  SetControlVisibility(a1 + 12304, 0);
  SetControlVisibility(a1 + 14728, 0);
  SetControlVisibility(a1 + 16048, 0);
  SetControlVisibility(a1 + 17952, 0);
  SetControlVisibility(a1 + 19640, 0);
  SetControlVisibility(a1 + 21780, 0);
  return SetControlVisibility(a1 + 3204, 0);
}
