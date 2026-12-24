#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    PlayMotionWithCallback(void *, int, MemberCallbackRecord);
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
  if (CountObjectArts(*game, gGraphicsMenuObject) == 1)
    space += CountArtBlocks(*game, gGraphicsMenuObject, gGraphicsMenuAnimation);
  if (space < menu->frameCost * frames) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    SetLargePromptLayoutMessage(menu, PROMPT_NO_ROOM, &menu->tilemaps[1], 512);
    MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_DRAW_CAPACITY];
    cb.encodedThisAdjustment -= 112;
    ShowPromptSingleA(menu, gNoCallback, cb);
    return;
  }
  menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
  MoveDisplayObjectTo(&menu->digitList, 72, 0, 8, 4);
  PlayMotionWithCallback(menu->controlC84, 0, gNoCallback);
  StartMotionDelay(&menu->vtable38, 8);
  int size = GetObjectSize(*game, gGraphicsMenuObject);
  if (size == GetObjectSize(*game, gGraphicsSelectorObject)) {
    SetMotionReverse(&menu->menuButtons[MENU_BUTTON_CANCEL], 0);
    MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_OPEN_COPY_PROMPT];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  } else {
    SetMotionOffset(&menu->resizeWidgets[RESIZE_FRAME], 0, 0);
    SetMotionOffset(&menu->resizeWidgets[RESIZE_CURSOR], 0, 0);
    MemberCallbackRecord cb = gObjectMenuCallbacks[CALLBACK_OPEN_RESIZE_SCREEN];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
  }
}
