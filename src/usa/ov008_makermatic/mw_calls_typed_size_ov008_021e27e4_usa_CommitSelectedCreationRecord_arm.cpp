/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeleteMakerSlot ov008_021e27e4_usa_CommitSelectedCreationRecord
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define ClearGameB target_0203029c
#define ClearRecord target_02031fa4
#define ClearComicB target_02032160
#define SetMakerSlotEntry target_0202a3dc
#define WriteSaveAndWait target_0202c25c
#define ShowMakerGameThumbnail target_021e2d8c
#define UpdateMakerSlotButtons target_021e2f18
#define FocusMakerSlot target_021e3118
#define DrawMakerSlotContents target_021e3244
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/makermatic.h"
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[], gSaveManager[];
void ClearGameB(u8 *), ClearRecord(u8 *), ClearComicB(u8 *),
    SetMakerSlotEntry(u8 *, int, int, int), WriteSaveAndWait(u8 *),
    ShowMakerGameThumbnail(MakerMatic *), UpdateMakerSlotButtons(MakerMatic *),
    FocusMakerSlot(MakerMatic *), DrawMakerSlotContents(MakerMatic *), PlaySoundEffect(u8 *, int);
}
#define HIGH_DIRTY 0xb08               /* SaveManagerHigh.dirty (wwdiy/save.h) */
#define SLOT_EMPTY 0                   /* a slot entry with no creation */

/* "Delete this game?" answered yes (MAKERMATIC_CB_DELETE_CONFIRMED):
 * clears the chosen slot's creation with the clear routine of its kind,
 * empties its slot entry, saves, and redraws the slot screen. */
extern "C" void DeleteMakerSlot(MakerMatic *scene) {
  switch (gMakerMaticKind) {
  case MAKERMATIC_KIND_GAME:
    ClearGameB(scene->slotData[gMakerMaticSlot]);
    break;
  case MAKERMATIC_KIND_RECORD:
    ClearRecord(scene->slotData[gMakerMaticSlot]);
    break;
  case MAKERMATIC_KIND_COMIC:
    ClearComicB(scene->slotData[gMakerMaticSlot]);
    break;
  }
  SetMakerSlotEntry(gSaveManager, gMakerMaticKind, gMakerMaticSlot, SLOT_EMPTY);
  gSaveManagerHigh[HIGH_DIRTY] = 1;
  if (gSaveManagerHigh[HIGH_DIRTY])
    WriteSaveAndWait(gSaveManager);
  ShowMakerGameThumbnail(scene);
  UpdateMakerSlotButtons(scene);
  FocusMakerSlot(scene);
  DrawMakerSlotContents(scene);
  PlaySoundEffect(scene->sounds[0], MAKERMATIC_SOUND_DELETED);
}
