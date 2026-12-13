/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMakerSlotButtons ov008_021e2f18_usa_UpdateRecordSlotActions
#define IsValidArchiveHeader target_0202da58
#define SetAnimationActive target_0200ee2c
#define DrawMakerSlotTitle target_021e2bc4
#define gMessageBank target_021a2760
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gMessageBank[];
int IsValidArchiveHeader(u8 *);
void SetAnimationActive(MakerMaticSprite *, int);
void DrawMakerSlotTitle(MakerMatic *, MakerMaticSprite *, u8 *), SetEntryAnimation(MakerMaticSprite *, int, int),
    SetControlVisibility(MakerMaticSprite *, int);
u8 *GetMessageString(u8 *, int);
}
/* The creation's title (RecordFile.title of wwdiy/record_player.h). */
#define CREATION_TITLE 28
#define CREATION_TITLE_END 52

/* Redraws the slots and the slot buttons: each slot's title ("Empty..."
 * for an empty slot) and animation, then which actions can be used for the
 * chosen slot: edit and delete for a filled slot, copy as well when the
 * other slot is empty, new and import for an empty slot. */
extern "C" void UpdateMakerSlotButtons(MakerMatic *scene) {
  int empty;
  u8 *creation;
  int i;
  for (i = 0; i < MAKERMATIC_SLOTS; i++) {
    creation = scene->slotData[i];
    if (IsValidArchiveHeader(creation)) {
      creation[CREATION_TITLE_END] = 0;
      DrawMakerSlotTitle(scene, &scene->slots[i + MAKERMATIC_SLOT_TITLE], creation + CREATION_TITLE);
    } else
      DrawMakerSlotTitle(scene, &scene->slots[i + MAKERMATIC_SLOT_TITLE],
                      GetMessageString(gMessageBank, MAKERMATIC_MSG_EMPTY));
    empty = !IsValidArchiveHeader(creation);
    SetEntryAnimation(&scene->slots[i], 0,
                    gMakerMaticKind * MAKERMATIC_SLOT_ANIMATIONS + empty);
  }
  scene->slotButtons[MAKERMATIC_SLOT_COPY].active = 0;
  u8 *chosen = scene->slotData[gMakerMaticSlot];
  u8 *other = scene->slotData[!gMakerMaticSlot];
  SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_COPY], 1);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 1);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_COPY_CANCEL], 0);
  SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_COPY_HERE], 0);
  if (IsValidArchiveHeader(chosen)) {
    scene->slotButtons[MAKERMATIC_SLOT_NEW].active = 0;
    scene->slotButtons[MAKERMATIC_SLOT_EDIT].active = 1;
    scene->slotButtons[MAKERMATIC_SLOT_DELETE].active = 1;
    scene->slotButtons[MAKERMATIC_SLOT_IMPORT].active = 0;
    if (!IsValidArchiveHeader(other))
      scene->slotButtons[MAKERMATIC_SLOT_COPY].active = 1;
  } else {
    scene->slotButtons[MAKERMATIC_SLOT_NEW].active = 1;
    scene->slotButtons[MAKERMATIC_SLOT_EDIT].active = 0;
    scene->slotButtons[MAKERMATIC_SLOT_DELETE].active = 0;
    scene->slotButtons[MAKERMATIC_SLOT_IMPORT].active = 1;
  }
}
