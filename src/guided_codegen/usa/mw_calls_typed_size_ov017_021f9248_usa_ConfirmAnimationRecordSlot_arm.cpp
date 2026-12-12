/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressCopyFromObjectButton ov017_021f9248_usa_ConfirmAnimationRecordSlot
#define gNoCallback target_020bfc00
#define gGraphicsMenuObject target_021a2c64
#define StartAnimationSourceSelector target_021f944c
#define GetObjectArtFrameCount target_02031458
#define ActivateButtonAndPlaySound target_02037bd4
#define gMessageBank target_021a2760
#define CountObjectAnimations target_02031408
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define GetMessageString target_0200c3cc
#define PlaySoundEffect target_02005ba4
#define ShowSelectionPromptMessage target_02038ab8
#define ConfigurePromptWindow_02038514 target_02038514
#define SizePromptToText target_020388fc
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *target_021cb850; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject; /* object chosen on the object screen */
extern u8 gMessageBank[];
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
int GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation, 0 when empty */
int CountObjectAnimations(u8 *, int);
unsigned GetObjectFrameTileCount(u8 *, int), GetFreeObjectTileCount(u8 *);
int GetMessageString(u8 *, int);
void PlaySoundEffect(GraphicsSound *, int),
    ShowSelectionPromptMessage(GraphicsObjectMenu *, int, GraphicsImageC *, int),
    StartAnimationSourceSelector(GraphicsObjectMenu *),
    ActivateButtonAndPlaySound(GraphicsObjectMenu *, GraphicsWidget *, int, int, int),
    ConfigurePromptWindow_02038514(GraphicsObjectMenu *, MemberCallbackRecord, MemberCallbackRecord),
    SizePromptToText(GraphicsObjectMenu *, GraphicsImageC *, int, int, int, int, int, int),
    ConfigurePromptActions_02038290(GraphicsObjectMenu *, u8 *, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord,
                                    MemberCallbackRecord, MemberCallbackRecord);
}

/* Entries of the callback table. */
#define CALLBACK_START_SOURCE_SELECTOR 80 /* StartAnimationSourceSelector */
#define CALLBACK_REFRESH_VIEW 81          /* RefreshGraphicsView */
#define PROMPT_NO_ROOM 0x100001
#define PROMPT_CONFIRM_COPY 0x100006
#define SOUND_REFUSE 3

/* 1 when one frame of the object fits the free object tiles. */
static inline int hasCapacity(u8 *data, int object) {
  unsigned count = GetObjectFrameTileCount(data, object);
  return count <= GetFreeObjectTileCount(data);
}

/* Press handler (table entry 48), probably the button that copies an
 * animation from another object: it goes on to StartAnimationSourceSelector,
 * which opens the animation source selector. Refuses (sound 3, prompt
 * 0x100001) when the chosen animation is empty and one frame does not fit
 * the free tiles. When the chosen animation has frames and is the
 * object's only one, asks first (prompt 0x100006, going on with entry
 * 80). */
extern "C" void PressCopyFromObjectButton(GraphicsObjectMenu *menu,
                                                              GraphicsWidget *button) {
  u8 **const game = &target_021cb850;
  if (!GetObjectArtFrameCount(*game, gGraphicsMenuObject, menu->animation) &&
      !hasCapacity(*game, gGraphicsMenuObject)) {
    PlaySoundEffect(&menu->soundEffects, SOUND_REFUSE);
    ShowSelectionPromptMessage(menu, PROMPT_NO_ROOM, &menu->tilemaps[1], 512);
    MemberCallbackRecord cb = target_02205524[CALLBACK_REFRESH_VIEW];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptWindow_02038514(menu, gNoCallback, cb);
  } else if (CountObjectAnimations(*game, gGraphicsMenuObject) == 1 &&
             GetObjectArtFrameCount(*game, gGraphicsMenuObject, menu->animation)) {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    int msg = GetMessageString(gMessageBank, PROMPT_CONFIRM_COPY);
    SizePromptToText(menu, &menu->tilemaps[1], msg, 512, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_02205524[CALLBACK_START_SOURCE_SELECTOR];
    cb.encodedThisAdjustment -= 112;
    ConfigurePromptActions_02038290(menu, 0, cb, gNoCallback, gNoCallback, gNoCallback,
                    gNoCallback);
  } else {
    ActivateButtonAndPlaySound(menu, button, 0, 1, 0);
    StartAnimationSourceSelector(menu);
  }
}
