/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReturnToMakerCategories ov008_021e0174_usa_ghidra
#define OpenCategorySelectionScreen target_021dfd6c
/* NAMES END */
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
