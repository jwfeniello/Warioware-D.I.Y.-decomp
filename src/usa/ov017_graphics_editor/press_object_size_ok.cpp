#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_game_systems.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern "C" {
extern u8 *gSaveWriteRecord;   /* the current game: GraphicsAppState.game of 021cad24 */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord gObjectMenuCallbacks[], gNoCallback;
void ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord);
/* Writes the size index (byte 0 of the object record). */
void SetObjectSize(u8 *, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_SHOW_COST 31         /* RefreshGraphicsView */
#define CALLBACK_COUNT_SIZE_COST 65   /* AnimateObjectOptionCost */
#define PROMPT_SIZE_DOES_NOT_FIT 0x100003
#define SOUND_REFUSE 3

/* Press handler of the size picker's OK button: when one frame of the
 * chosen size does not fit the free object tiles, plays sound 3 and shows
 * prompt 0x100003 with the cost summary (RefreshGraphicsView). Otherwise
 * presses the button, gives the object the chosen size, creates its
 * animation 0 and starts AnimateObjectOptionCost as the per-frame
 * callback (the control timer counts its frames). */
extern "C" void PressObjectSizeOk(GraphicsObjectMenu *menu, GraphicsWidget *button) {
  int size;
  u8 **game = &gSaveWriteRecord;
  unsigned capacity;
  size = menu->objectSize;
  capacity = GetFreeObjectTileCount(*game);
  int available = capacity >= GetArtBlocksPerFrame(size);
  if (!available) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    SetLargePromptLayoutMessage(menu, PROMPT_SIZE_DOES_NOT_FIT, &menu->tilemaps[2], 512);
    MemberCallbackRecord cb0 = gObjectMenuCallbacks[CALLBACK_SHOW_COST];
    cb0.encodedThisAdjustment -= 112;
    ShowPromptSingleA(menu, gNoCallback, cb0);
  } else {
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    SetObjectSize(*game, gGraphicsMenuObject, menu->objectSize);
    CreateObjectAnimation(*game, gGraphicsMenuObject, 0);
    menu->controlTimer = 0;
    MemberCallbackRecord cb1 = gObjectMenuCallbacks[CALLBACK_COUNT_SIZE_COST];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->updateCallback = cb1;
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  }
}
