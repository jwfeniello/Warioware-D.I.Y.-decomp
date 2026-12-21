#include "generated/member_callback.h"
typedef unsigned char u8;
#include "wwdiy/graphics_editor.h"

extern "C" {
extern u8 *gSaveWriteRecord;  /* the current game: GraphicsAppState.game of 021cad24 */
extern u8 gMainBg1[]; /* the tilemap the cost summary is drawn into */
extern int gGraphicsMenuObject;  /* object chosen on the object screen */
extern int gGraphicsSelectorObject;  /* object shown in the animation selector */
extern MemberCallbackRecord target_02205524[]; /* the object screen's callback table */
int GetFreeObjectTileCount(u8 *), CountArtBlocks(u8 *, int, int),
    GetObjectSize(u8 *, int);
void PlaySoundEffect(GraphicsSound *, int), CopyTilemap(u8 *, int, int, GraphicsImageC *),
    DrawNumberAlt(u8 *, int, int, int, int, int), DrawNumber(u8 *, int, int, int, int, int),
    DeleteObjectAnimation(u8 *, int, int),
    PopulateObjectAnimationSelector(GraphicsObjectMenu *, int, int),
    RenderResizedAnimationFrames(GraphicsObjectMenu *, int, int, int),
    SetUpAnimationPlayer(GraphicsObjectMenu *, int),
    SetObjectCapacitySprite_021ff348(GraphicsObjectMenu *, int),
    PlayMotionWithCallback(void *, int, MemberCallbackRecord);
}

/* Entries of the callback table. */
#define CALLBACK_RESET_COST_DISPLAY 25 /* ShowAnimationCost */
#define CALLBACK_RESET_FRAME_PANEL 26  /* ResetGraphicsAnimCallback */
#define SOUND_COUNT 39
#define COST_END_DELAY 30              /* frames shown after the count */

/* Action of the delete animation prompt (table entry 72), run every frame
 * with the control whose timer counts the frames: counts the tiles of the
 * chosen animation back onto the free tiles, one per frame, with sound 39
 * on every other one. Returns 0 until 30 frames after the count; then
 * deletes the animation, refills the animation selector, the previews and
 * the tile counter, restarts the frame panel and the cost display and
 * returns 1. */
extern "C" int AnimateAnimationDeletion(GraphicsObjectMenu *menu, GraphicsWidget *clock) {
  int frame;
  int available;
  int cost;
  u8 *data;
  u8 **const game = &gSaveWriteRecord;
  data = *game;
  frame = clock->timer >> 12;
  available = GetFreeObjectTileCount(data);
  cost = CountArtBlocks(data, gGraphicsSelectorObject, menu->animation);
  if (frame <= cost && (frame & 1))
    PlaySoundEffect(&menu->soundEffects, SOUND_COUNT);
  if (frame > cost)
    frame = cost;
  u8 *const layer = gMainBg1;
  CopyTilemap(layer, 3, 5, &menu->tilemaps[4]);
  DrawNumberAlt(layer, 9, 7, available + frame, 3, 15);
  DrawNumber(layer, 17, 7, cost - frame, 3, 15);
  DrawNumber(layer, 25, 7, available + cost, 3, 15);
  if (clock->timer < (cost + COST_END_DELAY) * 4096)
    return 0;
  DeleteObjectAnimation(*game, gGraphicsMenuObject, menu->animation);
  PopulateObjectAnimationSelector(menu, gGraphicsSelectorObject, menu->animation);
  int size = GetObjectSize(*game, gGraphicsMenuObject);
  menu->selectorObject = gGraphicsMenuObject;
  RenderResizedAnimationFrames(menu, size, 0, 0);
  SetUpAnimationPlayer(menu, size);
  SetObjectCapacitySprite_021ff348(menu, GetFreeObjectTileCount(*game));
  MemberCallbackRecord cb0 = target_02205524[CALLBACK_RESET_FRAME_PANEL];
  cb0.encodedThisAdjustment -= 112;
  PlayMotionWithCallback(&menu->framePanel, 0, cb0);
  MemberCallbackRecord cb1 = target_02205524[CALLBACK_RESET_COST_DISPLAY];
  cb1.encodedThisAdjustment -= 112;
  PlayMotionWithCallback(&menu->costList, 0, cb1);
  return 1;
}
