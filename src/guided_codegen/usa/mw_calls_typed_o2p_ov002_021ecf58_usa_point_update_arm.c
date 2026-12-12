/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowMenuScreenAndReleaseWidgets ov002_021ecf58_usa_point_update
#define ShowControlWithParams target_02012198
#define ReleaseWidgetBuffers target_0203b2e8
#define SetMenuDisplayStateAndZoom target_021e66e0
#define LoadMenuScreenBackgrounds target_021e69a8
#define SelectMenuCategoryAndRefresh target_021e7088
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_020c0b64[];
extern u8 target_021ef7c0[];
extern void ShowControlWithParams();
extern void ReleaseWidgetBuffers();
extern void SetMenuDisplayStateAndZoom();
extern void LoadMenuScreenBackgrounds();
extern void SelectMenuCategoryAndRefresh();

void ShowMenuScreenAndReleaseWidgets(undefined *arg0)

{
  int iVar1;
  
  ReleaseWidgetBuffers(arg0 + 0x225e4);
  SetMenuDisplayStateAndZoom(arg0,(*(u32 *)target_020c0b64),0,1);
  LoadMenuScreenBackgrounds(arg0,(*(u32 *)target_020c0b64),0,1);
  SelectMenuCategoryAndRefresh(arg0,(*(u32 *)target_020c0b64));
  ShowControlWithParams(arg0 + 0x2208c,1,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ef7c0+0x98));
      point.y = ((*(s32 *)(target_021ef7c0+0x9c))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(arg0 + 0x22140)) = point;
  }
  arg0[0x2dc53] = arg0[0x2dc53] & ~0x4u;
  return;
}
