/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCreationFromThisSave main_0202878c_usa_ast
#define CallIfEnabled target_020075e0_a2
#define MemClear target_020b68d0_a2
/* NAMES END */
#include "wwdiy/save.h"

#define gBackupDevice target_0219f920  /* cartridge backup (save) device */
extern u8 gBackupDevice[];
/* Fills 16 bytes (probably an id of the card) when the device is enabled. */
extern void CallIfEnabled(u8 *device, unsigned *out);
extern void MemClear(void *, int);

/* Returns 1 when `header` describes a creation made with this save: the
 * creation day, save id, device id and MAC address stored in it match. With
 * `ownOnly` set it must be one of the player's own (not a job or lesson). A
 * special package (design 8) always fails. */
int IsCreationFromThisSave(SaveRecord *save, CreationHeader *header, int ownOnly)
{
  unsigned deviceId[4];
  int i;

  if (ownOnly != 0 && header->origin != CREATION_OWN)
    return 0;
  if (save->createdDay != header->authorCreatedDay)
    return 0;
  if (save->saveId != header->authorSaveId)
    return 0;
  if (header->design == CREATION_DESIGN_SPECIAL)
    return 0;
  MemClear(deviceId, sizeof(deviceId));
  CallIfEnabled(gBackupDevice, deviceId);
  for (i = 0; i < 4; i++) {
    if (deviceId[i] != header->deviceId[i])
      return 0;
  }
  for (i = 0; i < 6; i++) {
    if (save->ownerMac[i] != header->authorMac[i])
      return 0;
  }
  return 1;
}
