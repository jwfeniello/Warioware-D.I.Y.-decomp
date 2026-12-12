/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressFrameCopyGridOk ov017_021fa388_usa_ConfirmFrameCopySize
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsSelectorObject target_021a2ba4
#define gNoCallback target_020bfc00
#define GetObjectSize target_02030fec
#define SetWidgetPosition target_0200e560
#define gSaveManagerHigh target_021cad24
#define gGraphicsMenuAnimation target_021a2ba0
#define GetFreeObjectTileCount target_0203135c
#define GetObjectArtFrameCount target_02031458
#define CountObjectAnimations target_02031408
#define CountArtBlocks target_02031200
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define ActivateButtonAndPlaySound target_02037bd4
#define RestartControlAnimation target_0200f274
#define SetAnimationActive target_0200ee2c
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsSelectorObject;                  /* object of the animation selector */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
unsigned short GetFreeObjectTileCount(u8 *);
int GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation */
int CountObjectAnimations(u8 *, int), CountArtBlocks(u8 *, int, int),
    GetObjectSize(u8 *, int);
void PlaySoundEffect(GraphicsSound *, int),
    ShowSelectionPromptMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    RestartControlAnimation(void *, int), SetAnimationActive(GraphicsWidget *, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    SetWidgetPosition(GraphicsWidget *, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_OPEN_RESIZE_SCREEN 32 /* OpenFrameResizeScreen */
#define CALLBACK_OPEN_COPY_PROMPT 60   /* OpenObjectFrameCopyPrompt */
#define CALLBACK_DRAW_CAPACITY 61      /* DrawObjectEditorCapacity */
#define PROMPT_NO_ROOM 0x100001
#define SOUND_REFUSE 3

/* Press handler of OK in the frame copy grid (table entry 7). The copied
 * animation needs frameCost tiles per frame; the free tiles count the
 * chosen animation's too when it is the object's only one. When they do
 * not fit, refuses (sound 3, prompt 0x100001). Otherwise marks the scene
 * busy, presses the button, slides the tile counter to x 72 and starts
 * the scene's control animation: for objects of the same size it ends in
 * OpenObjectFrameCopyPrompt (and turns off the cancel button), else the
 * resize frame and cursor go back to (0, 0) and it ends in
 * OpenFrameResizeScreen. */
extern "C" void PressFrameCopyGridOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
  int frames;
  int space;
  u8 **game;
  game = &gSaveManagerHigh.game;
  frames = GetObjectArtFrameCount(*game, gGraphicsSelectorObject, menu->animation);
  space = GetFreeObjectTileCount(*game);
  if (CountObjectAnimations(*game, gGraphicsMenuObject) == 1)
    space += CountArtBlocks(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
  if (space < menu->frameCost * frames) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    ShowSelectionPromptMessage(menu, PROMPT_NO_ROOM, &menu->tilemaps[1], 512);
    MemberCallbackRecord cb = target_02205524[CALLBACK_DRAW_CAPACITY];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(menu, gNoCallback, cb);
    return;
  }
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
  MoveWidgetToAbsolutePositionAlt(&menu->digitList, 72, 0, 8, 4);
  SetAnimationCallback(menu->controlC84, 0, gNoCallback);
  RestartControlAnimation(&menu->vtable38, 8);
  int size = GetObjectSize(*game, gGraphicsMenuObject);
  if (size == GetObjectSize(*game, gGraphicsSelectorObject)) {
    SetAnimationActive(&menu->menuButtons[MENU_BUTTON_CANCEL], 0);
    MemberCallbackRecord cb = target_02205524[CALLBACK_OPEN_COPY_PROMPT];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  } else {
    SetWidgetPosition(&menu->resizeWidgets[RESIZE_FRAME], 0, 0);
    SetWidgetPosition(&menu->resizeWidgets[RESIZE_CURSOR], 0, 0);
    MemberCallbackRecord cb = target_02205524[CALLBACK_OPEN_RESIZE_SCREEN];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  }
}
