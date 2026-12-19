/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartSpriteSwing ov004_021ded94_usa_body
#define ConstructWithVtable_021df3fc ov004_021df3fc_usa_call
#define DestructWidgetBase_021df41c ov004_021df41c_usa_call
#define DestructWidget_021df430 ov004_021df430_usa_call
#define InitMenuScene ov004_021dfe7c_usa_call
#define SwitchCompanyRoom ov004_021dff38_usa_call
#define SetSceneWidgetListVisibility ov004_021e0d4c_usa_call
#define StartWidgetMotionAtPosition ov004_021e4c34_usa_call
#define HideMenuSlotControls ov004_021e612c_usa_call
#define SelectMode0WithSound ov004_021e7614_usa_call
#define SelectMode1WithSound ov004_021e7674_usa_call
#define SelectMode2WithSound ov004_021e76d4_usa_call
#define GetTouchY ov004_021e7c00_usa_call
#define ShowThreeControls ov004_021e8808_usa_call
#define SetWidgetListVisibility target_020116a4
#define SetControlVisibility target_0200ea20
#define PlaySoundEffect target_02005ba4
#define PushShownMotionKeyframe target_0200d75c
#define MoveDisplayObjectToObject target_0200f144
#define AnimateLessonButtons target_021e4f64
#define LoadCompanyRoomGraphics target_021dff88
#define EnterCompanyRoom target_021e0e38
#define SetUpCompanyRoomDisplay target_021e20bc
#define InitCanvasSurface target_01ff82f0
#define GetTouchHistoryEntry target_02005950
#define DestroySoundHandle target_02005b70
#define AllocDynamicBuffer target_02007994
#define DestructSpriteImage target_02009ec8
#define LoadMessageBank target_0200c2e0
#define DestroyMemberAt20 target_0200cd04
#define PlaceDisplayObject target_0200ef44
#define ConstructDisplayContainer target_0200fe84
#define DestructDisplayContainerBase target_02011b80
#define InitializeScenePromptControls target_02035678
#define InitCompanyLabels target_021de5bc
#define ResetMenuModeWidgets target_021e2640
#define BuildCompanyWidgetTree target_021e2938
#define LoadCompanySpriteFiles target_021e2fcc
#define LoadCompanyTilemaps target_021e30c0
#define LoadCompanyMessages target_021e33e0
#define ReadJobStates target_021e375c
#define ReleaseCompanySceneResources target_021e3f28
#define StartLobbyZoom target_021ea290
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int InitCanvasSurface();
extern int GetTouchHistoryEntry();
extern int DestroySoundHandle();
extern int PlaySoundEffect();
extern int AllocDynamicBuffer();
extern int DestructSpriteImage();
extern int LoadMessageBank();
extern int DestroyMemberAt20();
extern int PushShownMotionKeyframe();
extern int SetControlVisibility();
extern int PlaceDisplayObject();
extern int MoveDisplayObjectToObject();
extern int ConstructDisplayContainer();
extern int SetWidgetListVisibility();
extern int DestructDisplayContainerBase();
extern int InitializeScenePromptControls();
extern int InitCompanyLabels();
extern int LoadCompanyRoomGraphics();
extern int EnterCompanyRoom();
extern int SetUpCompanyRoomDisplay();
extern int ResetMenuModeWidgets();
extern int BuildCompanyWidgetTree();
extern int LoadCompanySpriteFiles();
extern int LoadCompanyTilemaps();
extern int LoadCompanyMessages();
extern int ReadJobStates();
extern int ReleaseCompanySceneResources();
extern int AnimateLessonButtons();
extern int StartLobbyZoom();

u32 StartSpriteSwing(u32 arg0, u32 arg1, u32 arg2)
{
    *(volatile u32 *)(arg0 + 0x170u) = ((arg1 << 16) - arg1);
    *(volatile u32 *)(arg0 + 0x174u) = ((arg1 << 16) - arg1);
    *(volatile u16 *)((arg0 + 0x100u) + 0x78u) = ((arg2 << 8) - arg2);
    return (arg0 + 0x100u);
}

u32 * ConstructWithVtable_021df3fc(u32 *a1)
{
  ConstructDisplayContainer();
  *a1 = 0x21ed20cu;
  return a1;
}

int  DestructWidgetBase_021df41c(int a1)
{
  DestructDisplayContainerBase();
  return a1;
}

int  DestructWidget_021df430(int a1)
{
  DestructSpriteImage(a1 + 200);
  DestroySoundHandle(a1 + 192);
  DestroyMemberAt20(a1 + 36);
  return a1;
}

int  InitMenuScene(int a1)
{
  int v2;

  v2 = *(unsigned char *)0x21a2b5du;
  ReleaseCompanySceneResources();
  InitializeScenePromptControls(a1);
  LoadMessageBank(0x21a2760u, 8);
  LoadCompanyMessages(a1);
  ReadJobStates(a1);
  LoadCompanyTilemaps(a1);
  InitCompanyLabels(a1 + 12640);
  InitCanvasSurface(a1 + 12564, 12, 8);
  AllocDynamicBuffer(a1 + 12628, 256);
  SetUpCompanyRoomDisplay(a1, v2);
  LoadCompanySpriteFiles(a1);
  LoadCompanyRoomGraphics(a1, v2);
  BuildCompanyWidgetTree(a1);
  EnterCompanyRoom(a1, v2);
  *(u8 *)(a1 + 11080) = 0;
  return a1 + 0x2000;
}

int  SwitchCompanyRoom(int a1, int a2)
{
  int v4;

  ResetMenuModeWidgets(a1, *(unsigned char *)0x21a2b5du);
  v4 = *(unsigned char *)(a2 + 188);
  *(u8 *)0x21a2b5du = v4;
  SetUpCompanyRoomDisplay(a1, v4);
  LoadCompanyRoomGraphics(a1, v4);
  return EnterCompanyRoom(a1, v4);
}

int  SetSceneWidgetListVisibility(int a1, int a2)
{
  SetWidgetListVisibility(a1 + 62984);
  SetWidgetListVisibility(a1 + 63200, a2);
  SetWidgetListVisibility(a1 + 63416, a2);
  SetWidgetListVisibility(a1 + 63848, a2);
  SetWidgetListVisibility(a1 + 63632, a2);
  SetWidgetListVisibility(a1 + 64064, a2);
  SetWidgetListVisibility(a1 + 64280, a2);
  SetWidgetListVisibility(a1 + 64496, a2);
  SetWidgetListVisibility(a1 + 64712, a2);
  SetWidgetListVisibility(a1 + 64928, a2);
  SetWidgetListVisibility(a1 + 65144, a2);
  SetWidgetListVisibility(a1 + 65360, a2);
  SetWidgetListVisibility(a1 + 65576, a2);
  return SetWidgetListVisibility(a1 + 65792, a2);
}

int  StartWidgetMotionAtPosition(int a1, int a2)
{
  PlaceDisplayObject(a2, 30, 192);
  PushShownMotionKeyframe(a2 + 36, 0, -1, 0, 78, 0);
  PushShownMotionKeyframe(a2 + 36, 12, -1, 0, 78, 7);
  return PushShownMotionKeyframe(a2 + 36, 24, -1, 0, 19, 0);
}

int  HideMenuSlotControls(int a1, int a2)
{
  StartLobbyZoom(a1, a2, 16);
  SetWidgetListVisibility(a1 + 63200, 0);
  SetControlVisibility(a1 + 68952, 0);
  return SetControlVisibility(a1 + 69320, 0);
}

int  SelectMode0WithSound(int a1, int a2)
{
  int result;

  result = *(unsigned char *)0x21a2b71u;
  if ( *(u8 *)0x21a2b71u != 0 )
  {
    MoveDisplayObjectToObject(a1 + 97312, a2, 8, 4);
    *(u8 *)0x21a2b71u = 0;
    AnimateLessonButtons(a1, 0);
    *(u8 *)(a1 + 11120) = 1;
    return PlaySoundEffect(a1 + 288, 14);
  }
  return result;
}

int  SelectMode1WithSound(int a1, int a2)
{
  int result;

  result = *(unsigned char *)0x21a2b71u;
  if ( result != 1 )
  {
    MoveDisplayObjectToObject(a1 + 97312, a2, 8, 4);
    *(u8 *)0x21a2b71u = 1;
    AnimateLessonButtons(a1, 1);
    *(u8 *)(a1 + 11120) = 1;
    return PlaySoundEffect(a1 + 288, 14);
  }
  return result;
}

int  SelectMode2WithSound(int a1, int a2)
{
  int result;

  result = *(unsigned char *)0x21a2b71u;
  if ( result != 2 )
  {
    MoveDisplayObjectToObject(a1 + 97312, a2, 8, 4);
    *(u8 *)0x21a2b71u = 2;
    AnimateLessonButtons(a1, 2);
    *(u8 *)(a1 + 11120) = 1;
    return PlaySoundEffect(a1 + 288, 14);
  }
  return result;
}

int  GetTouchY(int a1)
{
  int v1;

  if ( *(u32 *)(a1 + 2068) == 1 )
    v1 = GetTouchHistoryEntry(a1, 0);
  else
    v1 = a1 + 2056;
  return *(unsigned short *)(v1 + 2);
}

int  ShowThreeControls(int a1)
{
  SetControlVisibility(a1 + 143680, 1);
  SetControlVisibility(a1 + 144048, 1);
  return SetControlVisibility(a1 + 144416, 1);
}
