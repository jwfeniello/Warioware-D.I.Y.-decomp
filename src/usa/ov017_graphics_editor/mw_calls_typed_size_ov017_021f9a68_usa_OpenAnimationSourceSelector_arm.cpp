/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelector ov017_021f9a68_usa_OpenAnimationSourceSelector
#define SetControlVisibility target_0200ea20
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define gGraphicsSelectorObject target_021a2ba4
#define JumpObjectMotionToEnd target_0200e360
#define gGraphicsMenuObject target_021a2c64
#define gSaveManagerHigh target_021cad24
#define gMessageBank target_021a2760
#define gScreens target_020c94f4
#define IsObjectSlotUsed target_02030964
#define GetMessageString target_0200c3cc
#define ShowAnimationSourcePrompt target_021fdb5c
#define RefreshObjectSlotIcons target_021fdf0c
#define ShowSourceObjectNameLabel target_021fe008
#define RefreshObjectAnimationPreviews target_021fe09c
#define LoadImportObjectScreen target_021fe200
#define RefreshSourceObjectButtons target_021fe8a8
#define SlideInImportSourceName target_021fe98c
#define ArrangeEditorFramePreviews target_021fe9f0
#define JumpObjectMotionToStart target_0200e47c
#define SetMotionReverse target_0200ee2c
#define MoveDisplayObjectTo target_0200f084
#define SetHelpText target_020176c4
#define SetEntryAnimation target_02011960
#define StartDisplayFade target_02012198
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern GraphicsAppState gSaveManagerHigh;
extern u8 gMessageBank[];
extern int gScreens[]; /* main screen settings (ScreenSettings in wwdiy/microgame_play.h) */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
int IsObjectSlotUsed(u8 *, int), GetMessageString(u8 *, int);
void ShowAnimationSourcePrompt(GraphicsObjectMenu *), RefreshObjectSlotIcons(GraphicsObjectMenu *),
    ShowSourceObjectNameLabel(GraphicsObjectMenu *), RefreshObjectAnimationPreviews(GraphicsObjectMenu *),
    LoadImportObjectScreen(GraphicsObjectMenu *), RefreshSourceObjectButtons(GraphicsObjectMenu *),
    SlideInImportSourceName(GraphicsObjectMenu *), ArrangeEditorFramePreviews(GraphicsObjectMenu *),
    JumpObjectMotionToEnd(void *), SetControlVisibility(void *, int), JumpObjectMotionToForwardEnd(void *),
    JumpObjectMotionToStart(GraphicsWidget *), SetMotionReverse(GraphicsWidget *, int),
    MoveDisplayObjectTo(GraphicsWidgetList *, int, int, int, int),
    SetHelpText(void *, int), SetEntryAnimation(GraphicsWidget *, int, int),
    StartDisplayFade(void *, int, int, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_SOURCE_OK 70     /* EditorAnimationButtonHandler_021f9f10 */
#define CALLBACK_SOURCE_CANCEL 51 /* EditorShowControlButtonHandler_021f9fa8 */
#define OBJECT_COUNT 15
#define SCREEN_BUSY 3             /* word 0x0C of the screen settings, probably a fade */
#define HELP_SOURCE_SELECTOR 0x110001

/* Opens the animation source selector (callback table entry 1), where an
 * object to copy an animation from is chosen. Without a selector object
 * (-1) it takes the first used object other than the chosen one. Shows
 * the prompt, the object list and the selected object's animations,
 * closes menu buttons 0-3, 5, 6 and 9, shows OK (only when an object was
 * found; its handler goes on to the frame copy grid) and cancel (back to
 * the object screen), hides the other panels, slides the tile counter to
 * x 72 and sets help message 0x110001. */
extern "C" void OpenAnimationSourceSelector(GraphicsObjectMenu *menu) {
  menu->controlFlags &= ~GRAPHICS_SCENE_BUSY;
  int find = gGraphicsSelectorObject == -1;
  if (find) {
    for (int i = 0; i < OBJECT_COUNT; i++)
      if (IsObjectSlotUsed(gSaveManagerHigh.game, i) &&
          gGraphicsMenuObject != i) {
        gGraphicsSelectorObject = i;
        break;
      }
  }
  ShowAnimationSourcePrompt(menu);
  RefreshObjectSlotIcons(menu);
  ShowSourceObjectNameLabel(menu);
  RefreshObjectAnimationPreviews(menu);
  LoadImportObjectScreen(menu);
  RefreshSourceObjectButtons(menu);
  if (find)
    SlideInImportSourceName(menu);
  ArrangeEditorFramePreviews(menu);
  JumpObjectMotionToEnd(menu->controlC84);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_OK], gGraphicsSelectorObject != -1);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[0]);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[1]);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[2]);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[3]);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[5]);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[6]);
  JumpObjectMotionToStart(&menu->menuButtons[MENU_BUTTON_OK]);
  SetMotionReverse(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  JumpObjectMotionToForwardEnd(&menu->menuButtons[MENU_BUTTON_BACK]);
  MoveDisplayObjectTo(&menu->digitList, 72, 0, 8, 4);
  JumpObjectMotionToEnd(&menu->digitList);
  SetControlVisibility(&menu->menuList, 1);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->objectList, 1);
  SetControlVisibility(&menu->resizePanel, 0);
  SetControlVisibility(&menu->previewList, 0);
  SetControlVisibility(&menu->sizeIconList, 0);
  SetHelpText(menu->helpText, GetMessageString(gMessageBank, HELP_SOURCE_SELECTOR));
  SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 0);
  MemberCallbackRecord cb0 = target_02205524[CALLBACK_SOURCE_OK];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_OK].pressCallback = cb0;
  MemberCallbackRecord cb1 = target_02205524[CALLBACK_SOURCE_CANCEL];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_CANCEL].pressCallback = cb1;
  if (gScreens[SCREEN_BUSY])
    StartDisplayFade(menu->fadeControl, 1, 16, 1, 1);
}
