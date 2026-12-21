#include "wwdiy/makermatic.h"

/* data_0219f010: a main binary block (layout unknown). */
extern unsigned char target_0219f010[];
extern void OpenCategorySelectionScreen();

/* Back to the category screen (MAKERMATIC_CB_BACK_TO_CATEGORIES): sets the
 * word at data_0219f010 + 0xD4 to 30 (meaning unknown) and opens the
 * category screen. */
void ReturnToMakerCategories(MakerMatic *scene)
{
  (*(unsigned int *)(target_0219f010 + 0xd4)) = 0x1e;
  OpenCategorySelectionScreen(scene);
  return;
}
