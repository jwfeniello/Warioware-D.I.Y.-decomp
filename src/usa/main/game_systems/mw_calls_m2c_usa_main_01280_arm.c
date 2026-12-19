/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CanOpenMakerMatic main_0202a29c_usa_m2c
#define CanOpenDojo main_0202a328_usa_m2c
/* NAMES END */
#include "wwdiy/save.h"

/* Steps of the first D.I.Y. 101 lesson of a kind that open the kind's
 * MakerMatic. */
#define GAME_MAKER_STEPS 7
#define RECORD_MAKER_STEPS 2
#define COMIC_MAKER_STEPS 2

/* Whether the player has just earned the MakerMatic of a kind: enough lesson
 * steps done, and not opened yet. The company (ov004) then announces it and
 * sets the flag. */
int CanOpenMakerMatic(SaveRecord *save, int kind) {
    int gameReady;
    int recordReady;
    int comicReady;

    if ((&save->gameMakerOpen)[kind] != 0) {
        return 0;
    }
    switch (kind) {
    case SAVE_KIND_GAME:
        if (save->lessonStepsDone[kind][0] >= GAME_MAKER_STEPS) {
            gameReady = 1;
        } else {
            gameReady = 0;
        }
        return gameReady;
    case SAVE_KIND_RECORD:
        if (save->lessonStepsDone[kind][0] >= RECORD_MAKER_STEPS) {
            recordReady = 1;
        } else {
            recordReady = 0;
        }
        return recordReady;
    case SAVE_KIND_COMIC:
        if (save->lessonStepsDone[kind][0] >= COMIC_MAKER_STEPS) {
            comicReady = 1;
        } else {
            comicReady = 0;
        }
        return comicReady;
    default:
        return 0;
    }
}

#define PROGRESS_DOJO_OPEN 7               /* progressFlags: the company's third door, the Assembly Dojo */
#define LAST_GAME_LESSON 2
#define LAST_GAME_LESSON_DONE 9

/* Whether the player has just earned the Assembly Dojo: the last game lesson
 * is done and its door is not open yet. */
int CanOpenDojo(SaveRecord *save) {
    if ((save->progressFlags[PROGRESS_DOJO_OPEN] == 0) &&
        (save->lessonStepsDone[SAVE_KIND_GAME][LAST_GAME_LESSON] >= LAST_GAME_LESSON_DONE)) {
        return 1;
    }
    return 0;
}
