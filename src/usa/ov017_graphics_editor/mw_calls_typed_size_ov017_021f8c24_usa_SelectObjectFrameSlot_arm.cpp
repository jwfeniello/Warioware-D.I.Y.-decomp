/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectObjectAnimation ov017_021f8c24_usa_SelectObjectFrameSlot
#define gGraphicsMenuObject target_021a2c64
#define MoveDisplayObjectToObject target_0200f144
#define gSaveManagerHigh target_021cad24
#define GetObjectSize target_02030fec
#define PlaySoundEffect target_02005ba4
#define PlayMotionWithCallback target_0200ee5c
#define RefreshObjectAnimationSelector_021fe400 target_021fe400
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
#define GetObjectFrameTileCount target_0203127c
#define GetObjectArtFrameCount target_02031458
#define SetMotionReverse target_0200ee2c
#define UpdateObjectMenuButtons target_021fe5a8
#define gNoCallback target_020bfc00
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsMenuObject; /* object chosen on the object screen */
/* The object screen's callback table and the empty callback. */
extern MemberCallbackRecord target_02205524[], gNoCallback;
unsigned short GetObjectFrameTileCount(u8 *, int);
int GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation, 0 when empty */
int GetObjectSize(u8 *, int);         /* object size 0-3 */
void PlaySoundEffect(GraphicsSound *, int), SetMotionReverse(GraphicsWidgetList *, int),
    PlayMotionWithCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    RefreshObjectAnimationSelector_021fe400(GraphicsObjectMenu *),
    UpdateObjectMenuButtons(GraphicsObjectMenu *),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int),
    MoveDisplayObjectToObject(GraphicsWidget *, GraphicsWidget *, int, int);
}

/* Entries of the callback table. */
#define CALLBACK_RESET_COUNTER_DISPLAY 87 /* ResetCounterDisplay */
#define CALLBACK_RESET_ANIM_CALLBACK 88   /* ResetGraphicsAnimCallback */

/* Press handler of the animation buttons (id 0x14 + animation).
 *
 * Normally (no copy pending) it chooses the animation: refreshes the
 * object's frame cost, and when the animation is new stores it, draws its
 * frames, moves the mark and the cursor onto the button, starts the
 * frame panel and costList animations with their callbacks and plays
 * sound 14. Pressing the chosen animation again only refreshes the
 * selector and the animation controls.
 *
 * While an animation is copied inside the object (copySourceAnimation
 * set), it takes only an empty animation other than the chosen one and
 * the source as the destination: stores it, turns off the frame panel,
 * moves only the cursor, draws the frames and plays sound 14. */
extern "C" void SelectObjectAnimation(GraphicsObjectMenu *menu,
                                                         GraphicsWidget *button) {
  int animation = button->id - ANIMATION_BUTTONS;
  if (menu->copySourceAnimation == -1) {
    u8 **game = &gSaveManagerHigh.game;
    menu->frameCost = GetObjectFrameTileCount(*game, gGraphicsMenuObject);
    if (menu->animation == animation) {
      RefreshObjectAnimationSelector_021fe400(menu);
      UpdateObjectMenuButtons(menu);
      return;
    }
    menu->animation = animation;
    int size = GetObjectSize(*game, gGraphicsMenuObject);
    menu->selectorObject = gGraphicsMenuObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    RefreshObjectAnimationSelector_021fe400(menu);
    MoveDisplayObjectToObject(&menu->animationWidgets[ANIMATION_MARK], button, 8, 4);
    MoveDisplayObjectToObject(&menu->animationWidgets[ANIMATION_CURSOR], button, 8, 4);
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_RESET_ANIM_CALLBACK];
      cb.encodedThisAdjustment -= 112;
      PlayMotionWithCallback(&menu->framePanel, 0, cb);
    }
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_RESET_COUNTER_DISPLAY];
      cb.encodedThisAdjustment -= 112;
      PlayMotionWithCallback(&menu->costList, 0, cb);
    }
    PlaySoundEffect(&menu->soundEffects, 14);
  } else {
    u8 **game = &gSaveManagerHigh.game;
    if (!GetObjectArtFrameCount(*game, gGraphicsMenuObject, animation) &&
        menu->animation != animation &&
        menu->copySourceAnimation != animation) {
      menu->animation = animation;
      SetMotionReverse(&menu->framePanel, 0);
      MoveDisplayObjectToObject(&menu->animationWidgets[ANIMATION_CURSOR], button, 8, 4);
      int size = GetObjectSize(*game, gGraphicsMenuObject);
      menu->selectorObject = gGraphicsMenuObject;
      RenderResizedAnimationFrames(menu, size, 0, 0);
      SetUpAnimationPlayer(menu, size);
      PlaySoundEffect(&menu->soundEffects, 14);
    }
  }
}
