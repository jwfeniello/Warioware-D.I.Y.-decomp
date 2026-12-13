/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CloseNameKeyboard ov002_021ecf58_usa_point_update
#define ShowControlWithParams target_02012198
#define ReleaseKeyboardSprites target_0203b2e8
#define SetViewDisplay target_021e66e0
#define LoadViewBackgrounds target_021e69a8
#define SetUpViewControls target_021e7088
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned char undefined;
typedef unsigned int undefined4;

extern u8 target_020c0b64[];   /* gShopView (wwdiy/shop.h) */
extern u8 target_021ef7c0[];   /* gShopSteps */
extern void ShowControlWithParams();
extern void ReleaseKeyboardSprites();
extern void SetViewDisplay();
extern void LoadViewBackgrounds();
extern void SetUpViewControls();

/* Step 61, run when the fade after the name keyboard ends: releases the
 * keyboard (ShopScene.keyboard, 0x225E4), shows view gShopView again
 * (display, backgrounds, controls), fades in over 16 frames
 * (ShopScene.fade, 0x2208C) with ResetEditorPositionState (gShopSteps[19],
 * word 0x98) as the fade's done callback (0x22140), and clears flags2
 * bit 2 (the name keyboard is open). Byte offsets as the matched code was
 * written. */
void CloseNameKeyboard(undefined *scene)

{

  ReleaseKeyboardSprites(scene + 0x225e4);
  SetViewDisplay(scene,(*(u32 *)target_020c0b64),0,1);
  LoadViewBackgrounds(scene,(*(u32 *)target_020c0b64),0,1);
  SetUpViewControls(scene,(*(u32 *)target_020c0b64));
  ShowControlWithParams(scene + 0x2208c,1,0x10,1,'\x01');
  {
      struct Point { int x,y; } point;
      point.x = (*(u32 *)(target_021ef7c0+0x98));
      point.y = ((*(s32 *)(target_021ef7c0+0x9c))) + -0x70;
      *(struct Point *)&(*(undefined4 *)(scene + 0x22140)) = point;
  }
  scene[0x2dc53] = scene[0x2dc53] & ~0x4u;
  return;
}
