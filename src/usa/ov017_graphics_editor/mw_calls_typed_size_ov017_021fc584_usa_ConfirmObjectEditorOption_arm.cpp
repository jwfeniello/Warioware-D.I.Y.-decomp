/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressObjectSizeOk ov017_021fc584_usa_ConfirmObjectEditorOption
#define gGraphicsMenuObject target_021a2c64
#define gSaveWriteRecord target_021cb850
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define SetLargePromptLayoutMessage target_02038ab8
#define ShowPromptSingleA target_02038514
#define ShowButtonStateAndPlaySound target_02037bd4
#define CreateObjectAnimation target_0202ed94
#define SetObjectSize target_02030fd8
#define GetArtBlocksPerFrame target_02031868
#define GetFreeObjectTileCount target_0203135c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern int gGraphicsMenuObject;   /* object chosen on the object screen */
extern u8 *gSaveWriteRecord;   /* the current game: GraphicsAppState.game of 021cad24 */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
void PlaySoundEffect(GraphicsSound *, int),
    SetLargePromptLayoutMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    ShowPromptSingleA(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    ShowButtonStateAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    CreateObjectAnimation(u8 *, int, int);
/* Writes the size index (byte 0 of the object record). */
void SetObjectSize(u8 *, int, int);
/* (n + 1) squared: the 16x16 cells of one frame of an object of size n. */
unsigned GetArtBlocksPerFrame(unsigned);
unsigned GetFreeObjectTileCount(u8 *);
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
    MemberCallbackRecord cb0 = target_02205524[CALLBACK_SHOW_COST];
    cb0.encodedThisAdjustment -= 112;
    ShowPromptSingleA(menu, gNoCallback, cb0);
  } else {
    ShowButtonStateAndPlaySound(menu, button, 0, 1, 0);
    SetObjectSize(*game, gGraphicsMenuObject, menu->objectSize);
    CreateObjectAnimation(*game, gGraphicsMenuObject, 0);
    menu->controlTimer = 0;
    MemberCallbackRecord cb1 = target_02205524[CALLBACK_COUNT_SIZE_COST];
    cb1.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->updateCallback = cb1;
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
  }
}
