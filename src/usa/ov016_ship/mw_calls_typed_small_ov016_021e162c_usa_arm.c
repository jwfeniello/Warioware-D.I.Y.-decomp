/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleAnimatedTileFrame ov016_021e162c_usa_call
#define AdvanceTileAnimationFrame ov016_021e1d2c_usa_call
#define UpdateControlIfInputActive ov016_021e25b4_usa_call
#define UpdateSceneWidgetMotion ov016_021e2c14_usa_call
#define StartWidgetPulseAnimation ov016_021e2cb0_usa_call
#define SetSceneControlsVisibility_021e2e78 ov016_021e2e78_usa_call
#define GetShipLogoPalette ov016_021e38b8_usa_body
#define SetControlVisibility target_0200ea20
#define PushShownMotionKeyframe target_0200d75c
#define LoadTileResourceAt target_02008fac
#define ClearMotion target_0200d814
#define IsTouchDown target_020059d8
#define CloseShippedMessage target_021e25f0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

extern int IsTouchDown();
extern int LoadTileResourceAt();
extern int PushShownMotionKeyframe();
extern int ClearMotion();
extern int SetControlVisibility();
extern int CloseShippedMessage();

int  ToggleAnimatedTileFrame(int a1)
{
  int v2;
  int v3;
  int v4;
  int v5;
  int v6;

  v2 = a1 + 49152;
  v3 = *(u32 *)(a1 + 50912) + 1;
  v4 = v3 & 1;
  v5 = a1 + 9528 + 20 * (v4 + 2);
  v6 = 0x21a0b20u;
  *(u32 *)(v2 + 1760) = v3;
  LoadTileResourceAt(v6, 0, v5);
  return LoadTileResourceAt(0x21a0ad0u, 0, a1 + 9528 + 20 * (v4 + 8));
}

int  AdvanceTileAnimationFrame(int a1)
{
  int v1;
  int v2;
  int v3;
  int v4;

  v1 = a1 + 49152;
  v2 = *(u32 *)(a1 + 50912) + 1;
  v3 = a1 + 9528 + 20 * ((v2 & 1) + 4);
  v4 = 0x21a0b48u;
  *(u32 *)(v1 + 1760) = v2;
  return LoadTileResourceAt(v4, 0, v3);
}

int  UpdateControlIfInputActive(int a1, int a2)
{
  int result;

  result = IsTouchDown(0x20c97d8u);
  if ( result != 0 )
  {
    result = *(u32 *)(a2 + 12);
    if ( result >= 122880 )
      return CloseShippedMessage(a1, a2);
  }
  return result;
}

int  UpdateSceneWidgetMotion(int a1, int a2)
{
  ClearMotion(a2 + 36);
  PushShownMotionKeyframe(a2 + 36, 0, -1, 0, 192, 1);
  PushShownMotionKeyframe(a2 + 36, 30, -1, 0, 192, 1);
  PushShownMotionKeyframe(a2 + 36, 60, -1, 0, 0, 0);
  return PushShownMotionKeyframe(a2 + 36, 80, -1, 0, 0, 0);
}

int  StartWidgetPulseAnimation(int a1, int a2)
{
  int result;

  ClearMotion(a2 + 36);
  PushShownMotionKeyframe(a2 + 36, 0, -1, 0, 0, 0);
  PushShownMotionKeyframe(a2 + 36, 4, -1, 0, 1, 0);
  PushShownMotionKeyframe(a2 + 36, 8, -1, 0, 0, 0);
  result = *(unsigned char *)(a2 + 44) | 2;
  *(u8 *)(a2 + 44) = result;
  return result;
}

int  SetSceneControlsVisibility_021e2e78(int a1)
{
  SetControlVisibility(a1 + 9768, 0);
  SetControlVisibility(a1 + 13296, 0);
  SetControlVisibility(a1 + 17192, 0);
  SetControlVisibility(a1 + 20720, 0);
  SetControlVisibility(a1 + 22040, 0);
  SetControlVisibility(a1 + 23360, 0);
  SetControlVisibility(a1 + 25784, 0);
  SetControlVisibility(a1 + 35416, 0);
  SetControlVisibility(a1 + 3204, 0);
  return SetControlVisibility(a1 + 50932, 0);
}

int  GetShipLogoPalette(int a1)
{
  int v1;
  int v2;
  int v3;
  int result;

  v1 = a1 + 49152;
  v2 = *(u32 *)(v1 + 1744);
  v3 = *(u32 *)(v1 + 1736);
  result = (unsigned short)v2;
  if ( v3 == v2 )
  {
    switch ( v3 )
    {
      case 0:
      case 1:
      case 3:
      case 6:
        result = 7;
        break;
      default:
        result = 6;
        break;
    }
  }
  return result;
}
