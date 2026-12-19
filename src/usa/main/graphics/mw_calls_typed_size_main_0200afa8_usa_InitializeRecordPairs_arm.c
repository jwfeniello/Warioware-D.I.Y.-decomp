/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetOamManagers main_0200afa8_usa_InitializeRecordPairs
#define NNS_G2dResetOamManExBuffer target_020891a4
#define NNS_G2dResetOamManagerBuffer target_02088ff4
/* NAMES END */
#include "wwdiy/widget.h"

/* NNS_G2dResetOamManExBuffer is probably NitroSystem's NNS_G2dResetOamManExBuffer. */
extern void NNS_G2dResetOamManExBuffer(OamManagerEx *), NNS_G2dResetOamManagerBuffer(OamManager *);

/* Empties both engines' extended and base OAM managers and their entry
 * counts, after the frame's entries went to the hardware (RunSceneLoop). */
void ResetOamManagers(OamSystem *system) {
  int i = 0;
  while (i < 2) {
    NNS_G2dResetOamManExBuffer(&system->managersEx[i]);
    NNS_G2dResetOamManagerBuffer(&system->managers[i]);
    system->entryCount[i] = 0;
    i++;
  }
}
