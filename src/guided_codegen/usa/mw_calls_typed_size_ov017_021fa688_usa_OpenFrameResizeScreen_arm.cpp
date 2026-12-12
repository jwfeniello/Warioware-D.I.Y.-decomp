/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenFrameResizeScreen ov017_021fa688_usa_OpenFrameResizeScreen
#define SetControlVisibility target_0200ea20
#define gGraphicsSelectorObject target_021a2ba4
#define GetObjectSize target_02030fec
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define ResetAnimationIfActive target_0200e460
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gGraphicsMenuObject target_021a2c64
#define ShowFrameResizePromptMsg0D target_021fdac4
#define ShowFrameResizePromptMsg11 target_021fdb10
#define LoadFrameResizeScreen target_021fe324
#define RenderResizedFramePreview target_021fde64
#define SetUpAnimationPlayer target_021ff4e0
#define SetModeIfChanged target_020176c4
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern int gGraphicsMenuObject; /* object chosen on the object screen (the copy destination) */
extern int gGraphicsSelectorObject; /* object of the animation selector (the copy source) */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
signed char GetObjectSize(u8 *, int); /* object size 0-3 */
void SetAnimationActive(GraphicsWidget *, int);
void ShowFrameResizePromptMsg0D(GraphicsObjectMenu *), ShowFrameResizePromptMsg11(GraphicsObjectMenu *),
    LoadFrameResizeScreen(GraphicsObjectMenu *, int),
    RenderResizedFramePreview(GraphicsObjectMenu *, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int),
    SetEntryAnimation(GraphicsWidget *, int, int), ResetAnimationIfActive(GraphicsWidget *),
    SetControlVisibility(GraphicsWidgetList *, int), SetModeIfChanged(void *, u8 *);
u8 *GetMessageString(u8 *, int);
}

/* Entries of the callback table. */
#define CALLBACK_RESIZE_BACK 56   /* ActivateGraphicsEditorControls */
#define CALLBACK_RESIZE_OK 57     /* ResetGraphicsToolControls */
#define CALLBACK_MOVE_CURSOR 58   /* MoveFrameResizeCursorWithButtons */
#define HELP_RESIZE_SMALLER 0x110003 /* destination smaller than the source */
#define HELP_RESIZE_LARGER 0x110004

/* Opens the frame resize screen (table entry 32), shown when the copy
 * source and destination objects differ in size: shows the prompt and the
 * screen for the larger size, the chosen frame and, centred at (128, 96),
 * the cursor with the smaller size (half size (small + 1) * 8 + 2). The
 * cursor moves with the buttons every frame
 * (MoveFrameResizeCursorWithButtons). Turns on OK and back (OK:
 * ResetGraphicsToolControls, back: ActivateGraphicsEditorControls), shows
 * the menu buttons and the resize panel instead of the animation list
 * and sets help message 0x110003 or 0x110004. */
extern "C" void OpenFrameResizeScreen(GraphicsObjectMenu *menu) {
  u8 **game = &gSaveManagerHigh.game;
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  signed char dest = GetObjectSize(*game, gGraphicsMenuObject);
  signed char source = GetObjectSize(*game, gGraphicsSelectorObject);
  int large = dest >= source ? dest : source;
  int small = dest <= source ? dest : source;
  if (dest < source)
    ShowFrameResizePromptMsg0D(menu);
  else
    ShowFrameResizePromptMsg11(menu);
  LoadFrameResizeScreen(menu, large);
  menu->selectorObject = gGraphicsSelectorObject;
  RenderResizedFramePreview(menu, dest);
  SetUpAnimationPlayer(menu, dest);
  SetEntryAnimation(&menu->resizeWidgets[RESIZE_FRAME], 0, menu->animation);
  menu->resizeWidgets[RESIZE_CURSOR].x = 128;
  menu->resizeWidgets[RESIZE_CURSOR].y = 96;
  SetEntryAnimation(&menu->resizeWidgets[RESIZE_CURSOR], 0, small);
  unsigned short extent = (small + 1) * 8 + 2;
  menu->resizeWidgets[RESIZE_CURSOR].halfWidth = extent;
  menu->resizeWidgets[RESIZE_CURSOR].halfHeight = extent;
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_MOVE_CURSOR];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->resizeWidgets[RESIZE_CURSOR].updateCallback = cb;
  }
  SetAnimationActive(&menu->menuButtons[MENU_BUTTON_OK], 1);
  SetAnimationActive(&menu->menuButtons[MENU_BUTTON_BACK], 1);
  ResetAnimationIfActive(&menu->menuButtons[MENU_BUTTON_OK]);
  ResetAnimationIfActive(&menu->menuButtons[MENU_BUTTON_BACK]);
  SetControlVisibility(&menu->menuList, 1);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->resizePanel, 1);
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_RESIZE_OK];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_OK].pressCallback = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_RESIZE_BACK];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_BACK].pressCallback = cb;
  }
  SetModeIfChanged(
      menu->helpText,
      GetMessageString(gMessageBank, dest < source ? HELP_RESIZE_SMALLER : HELP_RESIZE_LARGER));
}
