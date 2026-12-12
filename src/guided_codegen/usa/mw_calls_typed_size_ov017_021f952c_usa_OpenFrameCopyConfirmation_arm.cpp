/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCopyAnimationButton ov017_021f952c_usa_OpenFrameCopyConfirmation
#define gNoCallback target_020bfc00
#define CountArtBlocks target_02031200
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsSelectorObject target_021a2ba4
#define GetFreeObjectTileCount target_0203135c
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern int gGraphicsSelectorObject; /* object of the animation selector */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
unsigned short GetFreeObjectTileCount(u8 *);
unsigned short CountArtBlocks(u8 *, int, int); /* tiles used by an animation */
void PlaySoundEffect(GraphicsSound *, int),
    ShowSelectionPromptMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    RestartControlAnimation(void *, int), SetControlVisibility(GraphicsWidget *, int),
    SetAnimationCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_SELECT_COPY_DESTINATION 75 /* SelectAnimationCopyDestination */
#define CALLBACK_CANCEL_COPY 76             /* RestoreGraphicsSelection */
#define CALLBACK_CONFIRM_COPY 77            /* InitEditorControlPositionAndHide */
#define CALLBACK_REFRESH_VIEW 78            /* RefreshGraphicsView */
#define PROMPT_NO_ROOM_FOR_COPY 0x100002
#define SOUND_REFUSE 3

/* Press handler (table entry 19), probably the button that copies the
 * chosen animation inside the object. Stores the animation's tile cost in
 * frameCost and refuses (sound 3, prompt 0x100002) when the copy does not
 * fit the free tiles. Otherwise presses the button, leaves only the OK
 * and cancel menu buttons on (OK: InitEditorControlPositionAndHide,
 * cancel: RestoreGraphicsSelection), clears the frame panel and costList
 * callbacks, slides the tile counter to x 8 and the animation list to
 * (30, 23), and starts the scene's control animation with
 * SelectAnimationCopyDestination at its end. */
extern "C" void PressCopyAnimationButton(GraphicsObjectMenu *menu,
                                                             GraphicsWidget *button) {
  u8 **game = &gSaveManagerHigh.game;
  menu->frameCost =
      CountArtBlocks(*game, gGraphicsSelectorObject, menu->animation);
  u8 *save = *game;
  /* read again through a volatile: a plain read compiles differently */
  int animation = *(volatile int *)&menu->animation;
  int object = gGraphicsMenuObject;
  unsigned needed = CountArtBlocks(save, object, animation);
  bool enough = (needed <= GetFreeObjectTileCount(save)) ? 1 : 0;
  if (!enough) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    ShowSelectionPromptMessage(menu, PROMPT_NO_ROOM_FOR_COPY, &menu->tilemaps[2], 512);
    MemberCallbackRecord cb = target_02205524[CALLBACK_REFRESH_VIEW];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(menu, gNoCallback, cb);
    return;
  }
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  menu->menuButtons[0].active = 0;
  menu->menuButtons[1].active = 0;
  menu->menuButtons[4].active = 0;
  menu->menuButtons[5].active = 0;
  menu->menuButtons[6].active = 0;
  menu->menuButtons[MENU_BUTTON_OK].active = 1;
  menu->menuButtons[MENU_BUTTON_CANCEL].active = 1;
  menu->menuButtons[MENU_BUTTON_BACK].active = 0;
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_OK], 1);
  SetControlVisibility(&menu->menuButtons[MENU_BUTTON_CANCEL], 1);
  SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
  SetAnimationCallback(&menu->costList, 0, gNoCallback);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 8, 0, 8, 4);
  MoveWidgetToAbsolutePositionAlt(&menu->animationList, 30, 23, 8, 4);
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_CONFIRM_COPY];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_OK].pressCallback = cb;
  }
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_CANCEL_COPY];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->menuButtons[MENU_BUTTON_CANCEL].pressCallback = cb;
  }
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  RestartControlAnimation(&menu->vtable38, 8);
  {
    MemberCallbackRecord cb = target_02205524[CALLBACK_SELECT_COPY_DESTINATION];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  }
}
