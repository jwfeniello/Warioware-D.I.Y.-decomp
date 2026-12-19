/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetUnusedSceneGlobals main_020280f4_usa
#define ResetGameMakerGlobals main_02028168_usa
#define ResetGraphicsMenuGlobals main_020281ec_usa
#define ResetArrangementGlobals main_02028250_usa
#define ResetComicHomeGlobals main_0202828c_usa
#define GetLessonProgress main_0202a4b4_usa
/* NAMES END */
#include "wwdiy/scene_globals.h"
#include "wwdiy/save.h"

/* Declared as a word: with the struct type the stores come out in another
 * order. */
extern int gSceneGlobals;
#define GLOBALS ((SceneGlobals *)&gSceneGlobals)

/* The start values of the globals that nothing else is known to use. */
void ResetUnusedSceneGlobals(void) {
    GLOBALS->unused4C = 0;
    GLOBALS->unused15C = 0;
    GLOBALS->unused100 = 0;
    GLOBALS->unusedA4 = 0;
}

/* The start values of the game maker's globals (ov012). */
void ResetGameMakerGlobals(void) {
    GLOBALS->makerTab = 0;
    GLOBALS->makerItemIcon = 0;
    GLOBALS->makerArtItem = 0;
    GLOBALS->makerAssemblyItem = 0;
    GLOBALS->makerInfoItem = 0;
    GLOBALS->makerImporting = 0;
    GLOBALS->unknown140 = 0;
    GLOBALS->makerObject = 0;
}

/* The start values of the globals of the graphics editor's object screen
 * (ov017). */
void ResetGraphicsMenuGlobals(void) {
    GLOBALS->graphicsObjectExisted = 0;
    GLOBALS->graphicsMenuObject = 0;
    GLOBALS->graphicsMenuAnimation = 0;
    GLOBALS->graphicsSelectorObject = 0;
}

/* The start values of the globals of the record maker and its music editor
 * (ov013, ov018). */
void ResetArrangementGlobals(void) {
    GLOBALS->unknownC4 = 0;
    GLOBALS->musicSong = 0;
    GLOBALS->unknown0F = 0;
    GLOBALS->arrangementHighlightedSlot = 0;
    GLOBALS->unknown0E = 0;
    GLOBALS->unknown04 = 0;
    GLOBALS->unknownAC = 0;
    GLOBALS->arrangementOwnSong = 0;
    GLOBALS->arrangementSelectedSlot = 0;
    GLOBALS->unknown19 = 0;
    GLOBALS->unknownB0 = 0;
}

/* The start values of the comic maker's globals (ov014). */
void ResetComicHomeGlobals(void) {
    GLOBALS->comicHomeTab = 0;
    GLOBALS->comicGuidePose = 0;
    GLOBALS->comicSelectedPanel = 0;
    GLOBALS->comicImporting = 0;
}

/* The steps done in a D.I.Y. 101 series: `series` 0 to 2 of the games, and 0
 * for the one series of the records and of the comics. */
int GetLessonProgress(const SaveRecord *save, int kind, int series) {
    return save->lessonStepsDone[kind][series];
}
