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
