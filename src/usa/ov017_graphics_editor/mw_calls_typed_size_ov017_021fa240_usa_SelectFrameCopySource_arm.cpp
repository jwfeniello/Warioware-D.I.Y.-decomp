/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectFrameCopySource ov017_021fa240_usa_SelectFrameCopySource
#define gGraphicsSelectorObject target_021a2ba4
#define PlayMotionWithCallback target_0200ee5c
#define MoveDisplayObjectToObject target_0200f144
#define gSaveManagerHigh target_021cad24
#define GetObjectArtFrameCount target_02031458
#define GetObjectSize target_02030fec
#define PlaySoundEffect target_02005ba4
#define UpdateFrameCopyOkButton target_021feef0
#define RenderResizedAnimationFrames target_021fdd2c
#define SetUpAnimationPlayer target_021ff4e0
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern GraphicsAppState gSaveManagerHigh;
extern int gGraphicsSelectorObject; /* object of the animation selector */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
int GetObjectArtFrameCount(u8 *, int, int); /* frame count of an animation, 0 when empty */
int GetObjectSize(u8 *, int);         /* object size 0-3 */
void PlaySoundEffect(GraphicsSound *, int),
    PlayMotionWithCallback(GraphicsWidgetList *, int, MemberCallbackRecord),
    MoveDisplayObjectToObject(GraphicsWidget *, GraphicsWidget *, int, int),
    UpdateFrameCopyOkButton(GraphicsObjectMenu *),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int);
}

/* Entries of the callback table. */
#define CALLBACK_SHOW_COUNTER 22         /* ShowCounterDisplayAt20 */
#define CALLBACK_RESET_ANIM_CALLBACK 63  /* ResetGraphicsAnimCallback */
#define SOUND_SELECT 14

/* Press handler of the animation buttons in the frame copy grid (table
 * entry 100; id 0x14 + animation): takes an animation of the selector
 * object that has frames and is not chosen yet as the one to copy,
 * starts the frame panel and costList animations with their callbacks,
 * moves the mark and the cursor onto the button, updates the copy cost,
 * draws the animation's frames and plays sound 14. */
extern "C" void SelectFrameCopySource(GraphicsObjectMenu *menu,
                                                         GraphicsWidget *button) {
  int animation = button->id - ANIMATION_BUTTONS;
  u8 **game = &gSaveManagerHigh.game;
  if (GetObjectArtFrameCount(*game, gGraphicsSelectorObject, animation) &&
      menu->animation != animation) {
    menu->animation = animation;
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_RESET_ANIM_CALLBACK];
      cb.encodedThisAdjustment -= 112;
      PlayMotionWithCallback(&menu->framePanel, 0, cb);
    }
    {
      MemberCallbackRecord cb = target_02205524[CALLBACK_SHOW_COUNTER];
      cb.encodedThisAdjustment -= 112;
      PlayMotionWithCallback(&menu->costList, 0, cb);
    }
    MoveDisplayObjectToObject(&menu->animationWidgets[ANIMATION_MARK], button, 8, 4);
    MoveDisplayObjectToObject(&menu->animationWidgets[ANIMATION_CURSOR], button, 8, 4);
    UpdateFrameCopyOkButton(menu);
    int size = GetObjectSize(*game, gGraphicsSelectorObject);
    menu->selectorObject = gGraphicsSelectorObject;
    RenderResizedAnimationFrames(menu, size, 0, 0);
    SetUpAnimationPlayer(menu, size);
    PlaySoundEffect(&menu->soundEffects, SOUND_SELECT);
  }
}
