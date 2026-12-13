/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FocusMakerSlot ov008_021e3118_usa_FocusSelectedRecordSlot
#define MoveSpriteToObjectPos target_0200f144
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetAnimationActive target_0200ee2c
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
void MoveSpriteToObjectPos(MakerMaticSprite *, MakerMaticSprite *, int, int), UpdateAnimationTimer(u8 *),
    SetWidgetPosition(MakerMaticSprite *, int, int), PushControlAnimationKeyframe(u8 *, int),
    SetAnimationActive(MakerMaticSprite *, int);
}

/* Moves the slot cursor to the chosen slot, makes the chosen slot's title
 * bounce (the other's at rest), sets the slot label and greys out the
 * label sprite. */
extern "C" void FocusMakerSlot(MakerMatic *scene) {
  MoveSpriteToObjectPos(&scene->slots[MAKERMATIC_SLOT_CURSOR], &scene->slots[gMakerMaticSlot], 8,
                  4);
  scene->slots[MAKERMATIC_SLOT_CURSOR].active = 0;
  for (int i = 0; i < MAKERMATIC_SLOTS; i++) {
    MakerMaticSprite *title = &scene->slots[i + MAKERMATIC_SLOT_TITLE];
    UpdateAnimationTimer((u8 *)title + MAKERMATIC_MOTION_OFFSET);
    SetWidgetPosition(title, 0, 0);
  }
  /* The motion is addressed as bytes after the sprite: .motion compiles with
   * the offset folded into the array base. */
  PushControlAnimationKeyframe((u8 *)&scene->slots[gMakerMaticSlot + MAKERMATIC_SLOT_TITLE] + MAKERMATIC_MOTION_OFFSET,
                               MAKERMATIC_TITLE_BOUNCE);
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_GAME;
    break;
  case MAKERMATIC_KIND_RECORD:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_RECORD;
    break;
  case MAKERMATIC_KIND_COMIC:
    gMakerMaticLabel = gMakerMaticSlot + MAKERMATIC_LABEL_COMIC;
    break;
  }
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_LABEL], 0);
}
