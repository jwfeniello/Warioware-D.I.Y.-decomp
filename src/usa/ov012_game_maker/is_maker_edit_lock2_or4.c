typedef unsigned int uint;
#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_data.h"


/* Returns whether the edit lock is MAKER_EDIT_2 or MAKER_EDIT_LESSON,
 * where parts can be locked one by one; the copy button is hidden then
 * (RefreshCreationModeStatusDisplay). */
int IsMakerEditLock2Or4(void)

{
  if (gEditLock == MAKER_EDIT_2) {
    return 1;
  }
  return (uint)(gEditLock == MAKER_EDIT_LESSON);
}
