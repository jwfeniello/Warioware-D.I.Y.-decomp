/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SortListFiles ov005_021eb00c_usa_ReadTaggedTransferRecords
#define MatchesFilePattern target_021deaa8
#define ParseNumberText target_021dea28
#define MI_CpuCopy8 target_020956d8
#define str_WH000_000_0000_00_00 target_02203bb0
#define str_FH000_000_0000_00_00 target_02203bc8
#define str_TH000_000_0000_00_00_0000_00_00 target_02203bf8
#define GetTransferHolder target_020263b8
#define IsFileStartReached target_022015a0
#define IsFileEndNotPassed target_022016b0
#define SetWeeklyGameCount target_021f0938
#define SetBigNameGameCount target_021f0a5c
#define SetThemeGameCount target_021f0cb0
#define RequestThemeCount target_021eb1cc
/* NAMES END */
#include "wwdiy/center_calls.h"
extern "C" {
extern unsigned char *gCenterWork;
/* "WH000_000_0000-00-00", "FH000_000_0000-00-00" and
 * "TH000_000_0000-00-00_0000-00-00" */
extern unsigned char str_WH000_000_0000_00_00[], str_FH000_000_0000_00_00[], str_TH000_000_0000_00_00_0000_00_00[];
int GetTransferHolder(), MatchesFilePattern(CenterNdFile *, unsigned char *pattern),
    ParseNumberText(char *text), IsFileStartReached(CenterScene *, CenterNdFile *),
    IsFileEndNotPassed(CenterScene *, CenterNdFile *);
void MI_CpuCopy8(CenterNdFile *source, CenterNdFile *destination, int size),
    SetWeeklyGameCount(CenterScene *, int games), SetBigNameGameCount(CenterScene *, int games),
    SetThemeGameCount(CenterScene *, int theme, int games), RequestThemeCount(CenterScene *);
}
/* CenterStore's files, as offsets of CenterWork: the list files, the Weekly
 * Games' and the Big Name Games' list, the lists of two themes. */
#define LIST_FILE_COUNT (*(int *)(gCenterWork + 0x1044))
#define LIST_FILES ((CenterNdFile *)(gCenterWork + 0x1048))
#define WEEKLY_FILE ((CenterNdFile *)(gCenterWork + 0x15D0))
#define BIG_NAME_FILE ((CenterNdFile *)(gCenterWork + 0x1688))
#define THEME_FILES ((CenterNdFile *)(gCenterWork + 0x1A64))
#define THEME_COUNT (*(int *)(gCenterWork + 0x1738))
/* The second number of the name: "WH000_|000". */
#define GAME_COUNT_TEXT(file) (&(file)->name[6])

/* Step of the store's download: sorts the newest list files by the first
 * letter of their name: W the Weekly Games, F the Big Name Games, T the
 * winners of a theme, which have to be on sale today. The name also gives
 * the number of games. */
extern "C" void SortListFiles(CenterScene *scene) {
  GetTransferHolder();
  int count = LIST_FILE_COUNT;
  int themes = 0;
  for (int i = 0; i < count; i++) {
    CenterNdFile *file = LIST_FILES + i;
    switch ((signed char)file->name[0]) {
    case 'W':
      if (MatchesFilePattern(file, str_WH000_000_0000_00_00)) {
        MI_CpuCopy8(file, WEEKLY_FILE, sizeof(CenterNdFile));
        SetWeeklyGameCount(scene, ParseNumberText(GAME_COUNT_TEXT(WEEKLY_FILE)));
      }
      break;
    case 'F':
      if (MatchesFilePattern(file, str_FH000_000_0000_00_00)) {
        MI_CpuCopy8(file, BIG_NAME_FILE, sizeof(CenterNdFile));
        SetBigNameGameCount(scene, ParseNumberText(GAME_COUNT_TEXT(BIG_NAME_FILE)));
      }
      break;
    case 'T':
      if (themes < CENTER_THEMES && MatchesFilePattern(file, str_TH000_000_0000_00_00_0000_00_00) &&
          IsFileStartReached(scene, file) && IsFileEndNotPassed(scene, file)) {
        MI_CpuCopy8(file, THEME_FILES + themes, sizeof(CenterNdFile));
        SetThemeGameCount(scene, themes, ParseNumberText(GAME_COUNT_TEXT(THEME_FILES + themes)));
        THEME_COUNT = ++themes;
      }
      break;
    }
  }
  RequestThemeCount(scene);
}
