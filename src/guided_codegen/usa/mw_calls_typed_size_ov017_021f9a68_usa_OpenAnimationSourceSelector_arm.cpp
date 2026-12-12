/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenAnimationSourceSelector ov017_021f9a68_usa_OpenAnimationSourceSelector
#define SetControlVisibility target_0200ea20
#define CloseControlIfOpen target_0200e4a4
#define gGraphicsSelectorObject target_021a2ba4
#define SeekControlAnimationToEnd target_0200e360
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
#define LoadAnimationSourceScreen target_021fe200
#define RefreshSourceObjectButtons target_021fe8a8
#define OpenAnimationSourcePanel target_021fe98c
#define ArrangeEditorFramePreviews target_021fe9f0
#define EnableButtonAndRefresh target_0200e47c
#define SetAnimationActive target_0200ee2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetModeIfChanged target_020176c4
#define SetEntryAnimation target_02011960
#define ShowControlWithParams target_02012198
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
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
    LoadAnimationSourceScreen(GraphicsObjectMenu *), RefreshSourceObjectButtons(GraphicsObjectMenu *),
    OpenAnimationSourcePanel(GraphicsObjectMenu *), ArrangeEditorFramePreviews(GraphicsObjectMenu *),
    SeekControlAnimationToEnd(void *), SetControlVisibility(void *, int), CloseControlIfOpen(void *),
    EnableButtonAndRefresh(GraphicsWidget *), SetAnimationActive(GraphicsWidget *, int),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    SetModeIfChanged(void *, int), SetEntryAnimation(GraphicsWidget *, int, int),
    ShowControlWithParams(void *, int, int, int, int);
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
  LoadAnimationSourceScreen(menu);
  RefreshSourceObjectButtons(menu);
  if (find)
    OpenAnimationSourcePanel(menu);
  ArrangeEditorFramePreviews(menu);
  SeekControlAnimationToEnd(menu->controlC84);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_OK], gGraphicsSelectorObject != -1);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  CloseControlIfOpen(&menu->menuButtons[0]);
  CloseControlIfOpen(&menu->menuButtons[1]);
  CloseControlIfOpen(&menu->menuButtons[2]);
  CloseControlIfOpen(&menu->menuButtons[3]);
  CloseControlIfOpen(&menu->menuButtons[5]);
  CloseControlIfOpen(&menu->menuButtons[6]);
  EnableButtonAndRefresh(&menu->menuButtons[MENU_BUTTON_OK]);
  SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  CloseControlIfOpen(&menu->menuButtons[MENU_BUTTON_BACK]);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 72, 0, 8, 4);
  SeekControlAnimationToEnd(&menu->digitList);
  SetControlVisibility(&menu->menuList, 1);
  SetControlVisibility(&menu->animationList, 0);
  SetControlVisibility(&menu->objectList, 1);
  SetControlVisibility(&menu->resizePanel, 0);
  SetControlVisibility(&menu->previewList, 0);
  SetControlVisibility(&menu->sizeIconList, 0);
  SetModeIfChanged(menu->helpText, GetMessageString(gMessageBank, HELP_SOURCE_SELECTOR));
  SetEntryAnimation(&menu->menuButtons[MENU_BUTTON_OK], 0, 0);
  MemberCallbackRecord cb0 = target_02205524[CALLBACK_SOURCE_OK];
  cb0.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_OK].pressCallback = cb0;
  MemberCallbackRecord cb1 = target_02205524[CALLBACK_SOURCE_CANCEL];
  cb1.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_CANCEL].pressCallback = cb1;
  if (gScreens[SCREEN_BUSY])
    ShowControlWithParams(menu->fadeControl, 1, 16, 1, 1);
}
