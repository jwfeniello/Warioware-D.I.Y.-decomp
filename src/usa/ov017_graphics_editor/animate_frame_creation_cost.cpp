#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuAnimation; /* animation chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
unsigned short GetFreeObjectTileCount(u8 *);
int GetArtBlocksPerFrame(int); /* 16x16 cells of one frame for a size index */
void PlaySoundEffect(GraphicsSound *, int), SetFrameCopySprite_021ff414(GraphicsObjectMenu *, int),
    StartMotionDelay(void *, int), SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *, int),
    SetMotionReverse(GraphicsWidget *, int),
    PlayMotionWithCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    MoveDisplayObjectTo(GraphicsWidgetList *, int, int, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_RESET_COUNTER_DISPLAY 83 /* ShowAnimationCost */
#define CALLBACK_OPEN_NAME_EDITOR 84      /* OpenObjectNameEditor */
#define SOUND_COUNT 39
#define FRAMES_AFTER_COUNT 30

/* Per-frame callback started by BeginObjectFrameCreation: counts the free
 * tile counter down by the cost of one frame, one tile per frame with
 * sound 39 on every other tile. Thirty frames after the count it stops,
 * makes the chosen animation the current one, starts the scene's control
 * animation with OpenObjectNameEditor at its end, shows the new free tile
 * count, turns off menu buttons 0 and 6, clears the frame panel callback,
 * gives costList ShowAnimationCost and slides the tile counter to
 * x 72. */
extern "C" void AnimateFrameCreationCost(GraphicsObjectMenu *menu) {
  int timer = menu->controlTimer;
  int used = timer >> 12;
  int cost = GetArtBlocksPerFrame(menu->objectSize);
  if (cost >= used && (used & 1))
    PlaySoundEffect(&menu->soundEffects, SOUND_COUNT);
  u8 **game = &gSaveManagerHigh.game;
  if (used > cost)
    used = cost;
  SetFrameCopySprite_021ff414(menu, cost + GetFreeObjectTileCount(*game) - used);
  if (menu->controlTimer >= (cost + FRAMES_AFTER_COUNT) * 4096) {
    *(MemberCallbackRecord *)&menu->updateCallback = gNoCallback;
    gGraphicsMenuAnimation = menu->animation;
    menu->controlFlags |= GRAPHICS_SCENE_BUSY;
    StartMotionDelay(&menu->vtable38, 8);
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_OPEN_NAME_EDITOR];
      cb.encodedThisAdjustment -= 112;
      *(MemberCallbackRecord *)&menu->animationEndCallback = cb;
    }
    SetObjectCapacitySprite_021ff348(menu, cost + GetFreeObjectTileCount(*game) - used);
    SetMotionReverse(&menu->menuButtons[0], 0);
    SetMotionReverse(&menu->menuButtons[6], 0);
    PlayMotionWithCallback(&menu->framePanel, 0, gNoCallback);
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_RESET_COUNTER_DISPLAY];
      cb.encodedThisAdjustment -= 112;
      PlayMotionWithCallback(&menu->costList, 0, cb);
    }
    MoveDisplayObjectTo(&menu->digitList, 72, 0, 8, 4);
  }
}
