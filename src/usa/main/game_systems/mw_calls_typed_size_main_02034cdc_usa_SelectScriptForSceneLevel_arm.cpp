/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartTutorial main_02034cdc_usa_SelectScriptForSceneLevel
#define ClampInt_02034dec target_02034dec
#define gTutorialSeries3Files target_020b7d74
#define StartTutorialFile target_02034c58
/* NAMES END */
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"
// data_020b7d74: the file of each lesson of the third game series:
// {15, 16, 17, 18, 19, 20, 14, 21}, TutG3_2-TutG3_7, then TutG3_1 and
// TutG3_8.
struct SeriesFiles {
  int file[8];
};
extern "C" {
extern SeriesFiles gTutorialSeries3Files;
// (value, low, high): clamps *value.
void ClampInt_02034dec(int *, int, int);
// Starts tutorial file `file`.
void StartTutorialFile(TutorialScript *, int file);
}

#define SERIES_1_LAST_LEVEL 5      // TutG1_1-TutG1_6
#define SERIES_2_LAST_LEVEL 7      // TutG2_1-TutG2_8
#define SERIES_3_LAST_LEVEL 7

// Starts the tutorial for a kind of creation (enum SaveKind) and, for
// games, a series (0-2) and a lesson in it (clamped to the series): game
// series 1 is files 0-5, series 2 files 6-13, series 3 the files in
// data_020b7d74; the record tutorial is TUTORIAL_FILE_RECORD and the comic
// one TUTORIAL_FILE_COMIC. Kinds or series out of 0-2 do nothing.
extern "C" void StartTutorial(TutorialScript *script,
                                          int kind, int series, int level) {
  if (kind < 0 || kind >= SAVE_KINDS || series < 0 || series >= 3)
    return;
  int file = 0;
  switch (kind) {
  case SAVE_KIND_GAME:
    switch (series) {
    case 0:
      ClampInt_02034dec(&level, 0, SERIES_1_LAST_LEVEL);
      file = level;
      break;
    case 1:
      ClampInt_02034dec(&level, 0, SERIES_2_LAST_LEVEL);
      file = level + TUTORIAL_FILE_SERIES_2;
      break;
    case 2: {
      SeriesFiles files = gTutorialSeries3Files;
      ClampInt_02034dec(&level, 0, SERIES_3_LAST_LEVEL);
      file = files.file[level];
      break;
    }
    }
    break;
  case SAVE_KIND_RECORD:
    file = TUTORIAL_FILE_RECORD;
    break;
  case SAVE_KIND_COMIC:
    file = TUTORIAL_FILE_COMIC;
    break;
  }
  script->kind = kind;
  script->series = series;
  script->level = level;
  StartTutorialFile(script, file);
}
