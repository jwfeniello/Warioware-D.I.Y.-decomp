/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestThemeText ov005_021eb2c8_usa_ValidateTransferRecords
#define ParseNumberText target_021dea28
#define GetTransferContext_020263b8 target_020263b8
#define MatchesFilePattern target_021deaa8
#define ClearThemeShelves target_021f0c44
#define SetTransferRequest16C target_020267b0
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
#define kReadThemeText gCenterSteps[366]  /* 021eb3ec */
extern "C" {
extern unsigned char *gCenterWork;
int GetTransferContext_020263b8(), MatchesFilePattern(CenterNdFile *, unsigned char *pattern),
    ParseNumberText(unsigned char *text);
extern unsigned char target_02203b74[];            /* "CT000.txt" */
void ClearThemeShelves(CenterScene *);
void SetTransferRequest16C(int worker, CenterNdFile *file, unsigned char *text, int size); /* downloads a file */
}
/* Fields of CenterStore as offsets of CenterWork. */
#define THEME (*(int *)(gCenterWork + 0xf94))
#define THEME_COUNT (*(int *)(gCenterWork + 0x1738))
#define THEME_TEXT_FILES ((CenterNdFile *)(gCenterWork + 0x173c))
#define THEME_FILES ((CenterNdFile *)(gCenterWork + 0x1a64))
#define THEME_TEXTS (gCenterWork + 0x189c)

/* Step of the store's download: each text file of a theme has to fit, in
 * name, size and number, the theme's list of games; else the themes are
 * dropped. Downloads the text of the next theme. */
extern "C" void RequestThemeText(CenterScene *scene) {
  int worker = GetTransferContext_020263b8();
  int bad = 0;
  for (int i = 0; i < THEME_COUNT; i++) {
    CenterNdFile *textFile = THEME_TEXT_FILES + i;
    CenterNdFile *listFile = THEME_FILES + i;
    if ((unsigned)textFile->size > CENTER_THEME_TEXT - 4) {
      bad = 1;
      break;
    }
    if (!MatchesFilePattern(textFile, target_02203b74)) {
      bad = 1;
      break;
    }
    int textNumber = ParseNumberText((unsigned char *)textFile + CENTER_FILE_NUMBER);
    int listNumber = ParseNumberText((unsigned char *)listFile + CENTER_FILE_NUMBER);
    if (listNumber != textNumber) {
      bad = 1;
      break;
    }
  }
  if (bad)
    ClearThemeShelves(scene);
  int theme = THEME;
  if (theme < THEME_COUNT) {
    SetTransferRequest16C(worker, THEME_TEXT_FILES + theme, THEME_TEXTS + theme * CENTER_THEME_TEXT,
                          CENTER_THEME_TEXT - 4);
  }
  scene->requestStep = kReadThemeText;
}
