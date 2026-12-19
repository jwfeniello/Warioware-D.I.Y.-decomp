/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ReadThemeText ov005_021eb3ec_usa_AdvanceTransferRecord
#define ClearThemeShelves target_021f0c44
#define HasDatePairFormat target_022014c8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kRequestThemeText gCenterSteps[365]  /* 021eb2c8 */
#define kFinishStoreDownload gCenterSteps[364]  /* 021eb4b4 */
extern "C" {
extern unsigned char *gCenterWork;
void ClearThemeShelves(CenterScene *);
int HasDatePairFormat(CenterScene *, unsigned char *text);
}
/* Fields of CenterStore as offsets of CenterWork. */
#define THEME (*(int *)(gCenterWork + 0xf94))
#define THEME_COUNT (*(int *)(gCenterWork + 0x1738))
#define THEME_TEXTS (gCenterWork + 0x189c)

/* Step of the store's download: checks the text that has come and goes on
 * with the next theme, or ends the download. */
extern "C" void ReadThemeText(CenterScene *scene) {
  int theme = THEME;
  if (theme < THEME_COUNT) {
    if (!HasDatePairFormat(scene, THEME_TEXTS + theme * CENTER_THEME_TEXT)) {
      ClearThemeShelves(scene);
    } else {
      ++THEME;
      if (THEME < THEME_COUNT) {
        scene->requestStep = kRequestThemeText;
        return;
      }
    }
  }
  THEME = 0;
  scene->requestStep = kFinishStoreDownload;
}
