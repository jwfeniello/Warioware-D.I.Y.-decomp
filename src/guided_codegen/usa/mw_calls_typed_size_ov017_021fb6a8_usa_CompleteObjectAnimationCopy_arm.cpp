/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CompleteObjectAnimationCopy ov017_021fb6a8_usa_CompleteObjectAnimationCopy
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define gGraphicsSelectorObject target_021a2ba4
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gSaveWriteRecord target_021cb850
#define gGraphicsMenuObject target_021a2c64
#define gGraphicsMenuAnimation target_021a2ba0
#define GetFreeObjectTileCount target_0203135c
#define CountArtBlocks target_02031200
#define SetFrameCopySprite_021ff414 target_021ff414
#define CopyObjectAnimation target_0202f5e8
#define UpdateObjectMenuButtons target_021fe5a8
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord; /* the current game: GraphicsAppState.game of 021cad24 */
extern int gGraphicsMenuObject, gGraphicsMenuAnimation; /* object and animation chosen on the object screen */
extern int gGraphicsSelectorObject;                  /* object of the animation selector */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
int GetFreeObjectTileCount(u8 *), CountArtBlocks(u8 *, int, int);
void PlaySoundEffect(GraphicsSound *, int), SetFrameCopySprite_021ff414(GraphicsObjectMenu *, int),
    /* (game, source object, destination object, source animation,
     *  destination animation, 1, x offset, y offset) */
    CopyObjectAnimation(u8 *, int, int, int, int, int, int, int),
    SetAnimationCallback(void *, int, MemberCallbackRecord),
    MoveWidgetToAbsolutePositionAlt(GraphicsWidgetList *, int, int, int, int),
    UpdateObjectMenuButtons(GraphicsObjectMenu *), RestartControlAnimation(void *, int);
}

#define CALLBACK_OPEN_OBJECT_SCREEN 96 /* OpenObjectFrameEditor */
#define SOUND_COUNT 39
#define SOUND_DONE 35
#define FRAMES_AFTER_COUNT 30

/* Per-frame callback of a copy inside the object (table entry 101,
 * started by InitEditorControlPositionAndHide): counts the free tile
 * counter down by the tiles of the copied animation, one a frame, with
 * sound 39 on every other one. Thirty frames after the count it stops,
 * copies copySourceAnimation over the chosen animation, puts the panels
 * back, makes the copy the current animation, ends the copy
 * (copySourceAnimation -1), starts the scene's control animation with
 * OpenObjectFrameEditor at its end and plays sound 35. */
extern "C" void CompleteObjectAnimationCopy(GraphicsObjectMenu *menu) {
  int counted;
  int cost;
  u8 **const game = &gSaveWriteRecord;
  counted = menu->controlTimer >> 12;
  cost = CountArtBlocks(*game, gGraphicsMenuObject, menu->copySourceAnimation);
  if (counted <= cost && !(counted & 1))
    PlaySoundEffect(&menu->soundEffects, SOUND_COUNT);
  if (counted > cost)
    counted = cost;
  SetFrameCopySprite_021ff414(menu, GetFreeObjectTileCount(*game) - counted);
  if (menu->controlTimer >= (cost + FRAMES_AFTER_COUNT) * 4096) {
    *(MemberCallbackRecord *)&menu->updateCallback = gNoCallback;
    CopyObjectAnimation(*game, gGraphicsSelectorObject, gGraphicsSelectorObject,
                    menu->copySourceAnimation, menu->animation, 1, 0, 0);
    SetAnimationCallback(menu->controlC84, 0, gNoCallback);
    MoveWidgetToAbsolutePositionAlt(&menu->animationList, 0, 0, 8, 4);
    SetAnimationCallback(&menu->framePanel, 0, gNoCallback);
    SetAnimationCallback(&menu->costList, 0, gNoCallback);
    MoveWidgetToAbsolutePositionAlt(&menu->digitList, 0, 0, 8, 4);
    gGraphicsMenuAnimation = menu->animation;
    menu->copySourceAnimation = -1;
    UpdateObjectMenuButtons(menu);
    RestartControlAnimation(&menu->vtable38, 8);
    MemberCallbackRecord cb = target_02205524[CALLBACK_OPEN_OBJECT_SCREEN];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
    PlaySoundEffect(&menu->soundEffects, SOUND_DONE);
  }
}
