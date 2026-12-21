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
