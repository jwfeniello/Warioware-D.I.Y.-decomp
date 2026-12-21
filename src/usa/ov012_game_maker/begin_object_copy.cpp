#include "generated/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"
extern "C" {
void CopyWholeTilemap(u8 *, int, u8 *), CopyTilemap(u8 *, int, int, u8 *),
    SetControlVisibility(u8 *, int), PlaceDisplayObject(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), MoveDisplayObjectTo(u8 *, int, int, int, int),
    StartMotionDelay(u8 *, u16);
}
extern "C" {
extern int gMakerArtItem, gMakerObject;
int IsObjectSlotUsed(u8 *, int);
void MoveDisplayObjectToObject(u8 *, u8 *, int, int), LayoutMakerAnimationPreviews(u8 *, int, int),
    SetMotionReverse(u8 *, int);
}
extern "C" u8 gSaveManagerHigh[];

/* Starts choosing the target of an object copy: unlocks input, keeps the
 * art item as copySourceItem, greys out and locks the buttons of the used
 * objects, marks the source button, moves the cursor to the first unused
 * object and shows the copy panel instead of objectPanel, with the tabs
 * locked. */
extern "C" void BeginObjectCopy(MicrogameMaker *scene) {
  int i = 0;
  u8 **owner = (u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET);
  scene->base.control.flags &= ~MAKER_LOCKED;
  scene->copySourceItem = gMakerArtItem;
  for (i = 0; i < MAKER_OBJECTS; i++) {
    if (IsObjectSlotUsed((*owner), i)) {
      MakerWidget *w = &scene->artButtons[i + 1];
      w->attributes = (w->attributes & ~MAKER_PALETTE_MASK) | MAKER_PALETTE_GREY;
      w->flags |= MAKER_LOCKED;
    }
  }
  MakerWidget *old = &scene->artButtons[scene->copySourceItem];
  old->attributes = (old->attributes & ~MAKER_PALETTE_MASK) | MAKER_PALETTE_CHOSEN;
  for (int i = 0; i < MAKER_OBJECTS; i++) {
    if (!IsObjectSlotUsed((*owner), i)) {
      gMakerArtItem = i + 1;
      gMakerObject = gMakerArtItem - 1;
      break;
    }
  }
  MoveDisplayObjectToObject((u8 *)&scene->artButtons[ART_BUTTON_CURSOR], (u8 *)&scene->artButtons[gMakerArtItem], 8, 4);
  LayoutMakerAnimationPreviews((u8 *)scene, gMakerArtItem - 1, 0);
  SetMotionReverse((u8 *)&scene->objectNameList, 0);
  SetMotionReverse((u8 *)&scene->costList, 0);
  scene->tabGroup.flags |= MAKER_LOCKED;
  SetControlVisibility((u8 *)&scene->objectPanel, 0);
  SetControlVisibility((u8 *)&scene->copyPanel, 1);
}
