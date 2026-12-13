/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginObjectCopy ov012_021e3198_usa_SelectFirstAvailableCreationSlot
#define SetControlVisibility target_0200ea20
#define IsObjectSlotUsed target_02030964
#define SetAnimationActive target_0200ee2c
#define MoveSpriteToObjectPos target_0200f144
#define LayoutMakerAnimationPreviews target_021e896c
#define gSaveManagerHigh target_021cad24
#define LoadTileResourceAt target_02008fac
#define CopyTilemap target_02008fe0
#define SetControlPositionAndRefresh target_0200ef44
#define SetSpriteAnimationIndex target_0200aa2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define RestartControlAnimation target_0200f274
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef unsigned short u16;
#include "wwdiy/microgame_maker.h"
extern "C" {
void LoadTileResourceAt(u8 *, int, u8 *), CopyTilemap(u8 *, int, int, u8 *),
    SetControlVisibility(u8 *, int), SetControlPositionAndRefresh(u8 *, int, int),
    SetSpriteAnimationIndex(u8 *, int), MoveWidgetToAbsolutePositionAlt(u8 *, int, int, int, int),
    RestartControlAnimation(u8 *, u16);
}
extern "C" {
extern int gMakerArtItem, gMakerObject;
int IsObjectSlotUsed(u8 *, int);
void MoveSpriteToObjectPos(u8 *, u8 *, int, int), LayoutMakerAnimationPreviews(u8 *, int, int),
    SetAnimationActive(u8 *, int);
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
  MoveSpriteToObjectPos((u8 *)&scene->artButtons[ART_BUTTON_CURSOR], (u8 *)&scene->artButtons[gMakerArtItem], 8, 4);
  LayoutMakerAnimationPreviews((u8 *)scene, gMakerArtItem - 1, 0);
  SetAnimationActive((u8 *)&scene->objectNameList, 0);
  SetAnimationActive((u8 *)&scene->costList, 0);
  scene->tabGroup.flags |= MAKER_LOCKED;
  SetControlVisibility((u8 *)&scene->objectPanel, 0);
  SetControlVisibility((u8 *)&scene->copyPanel, 1);
}
