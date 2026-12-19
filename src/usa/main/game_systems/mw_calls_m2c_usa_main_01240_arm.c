/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetCompanyGlobals main_02028350_usa_m2c
#define ResetMicrogamePlayGlobals main_020282ac_usa_m2c
#define UpdateBootScene main_0202854c_usa_m2c
#define StartBootScene main_02028540_usa_m2c
#define ResetMusicEditorGlobals main_0202820c_usa_m2c
#define ResetSaveData main_0202876c_usa_m2c
#define ResetGraphicsEditorGlobals main_02028198_usa_m2c
#define ReplaceSceneMode target_02002288
#define InitSceneGlobals target_02028050
#define InitSaveDataAndClear target_0202874c
/* NAMES END */
#include "wwdiy/scene_globals.h"
#include "wwdiy/save.h"

void ReplaceSceneMode();
void InitSceneGlobals();
void InitSaveDataAndClear();
extern int gSaveRecord2000;
/* Declared as words: with the struct types the stores come out in another
 * order. */
extern int gSceneGlobals, gSceneGlobalDefaults;
#define GLOBALS ((SceneGlobals *)&gSceneGlobals)
#define DEFAULTS ((SceneGlobalDefaults *)&gSceneGlobalDefaults)

/* The start values of the company's globals (ov004). */
void ResetCompanyGlobals(void) {
    GLOBALS->companyRoom = 0;
    GLOBALS->unknown16 = 0;
    GLOBALS->companyDoor = 0;
    DEFAULTS->companyJob = -1;
    GLOBALS->companyJobTop = 0;
    GLOBALS->companyStep = 0;
    GLOBALS->companyStepTop = 0;
    GLOBALS->companyLessonKind = 0;
    GLOBALS->companyLesson = 0;
    GLOBALS->companyEntry = 0;
    GLOBALS->unknown11 = 0;
    GLOBALS->unknown08 = 0;
    GLOBALS->unknown13 = 0;
    GLOBALS->unknown10 = 0;
    GLOBALS->unknown05 = 0;
    GLOBALS->unknown0D = 0;
}

/* The start values of the globals of microgame play (ov020). */
void ResetMicrogamePlayGlobals(void) {
    GLOBALS->playMode = 0;
    GLOBALS->playMaxLives = 0;
    GLOBALS->playGame = 0;
    GLOBALS->playHighScores = 0;
    GLOBALS->playHighScoreCount = 0;
    GLOBALS->playSet = 0;
    GLOBALS->playRoundRule = 0;
    DEFAULTS->playTempo = 120;
    DEFAULTS->playList = 0;
    GLOBALS->playListLength = 0;
}

#define SCENE_MODE_TITLE 1                 /* enum SceneMode of wwdiy/scene_manager.h */
/* The scene manager of a scene (SceneBase.manager). */
#define SCENE_MANAGER(scene) (((int *)(scene))[4])

/* CBoot's frame update: the boot scene only goes on to the title screen. */
void UpdateBootScene(void *scene) {
    ReplaceSceneMode(SCENE_MANAGER(scene), SCENE_MODE_TITLE);
}

/* CBoot's start function. */
void StartBootScene(void) {
    InitSceneGlobals();
}

/* The start values of the globals of the song editor for games (ov018). */
void ResetMusicEditorGlobals(void) {
    GLOBALS->unknown8C = 0;
    GLOBALS->musicEditSong = 0;
    GLOBALS->unknownF0 = 0;
    GLOBALS->musicEditTrack = 0;
    GLOBALS->musicEditPatternIndex = 0;
    GLOBALS->unknownE4 = 0;
    DEFAULTS->unknown0C = -1;
    GLOBALS->unknown88 = 0;
    DEFAULTS->unknown03 = 1;
}

/* SaveRecord.progressFlags[i] (0x2b1c + i), reached through gSaveRecord2000. */
#define PROGRESS_FLAG(i) (((signed char *)&gSaveRecord2000)[0xB1C + (i)])

/* Makes a new save record and sets two of its progress flags; their meaning
 * is not known. */
void ResetSaveData(void) {
    InitSaveDataAndClear();
    PROGRESS_FLAG(0) = 1;
    PROGRESS_FLAG(4) = 1;
}

/* The start values of the graphics editor's globals (ov017). */
void ResetGraphicsEditorGlobals(void) {
    GLOBALS->graphicsEditTarget = 0;
    GLOBALS->graphicsEditObject = 0;
    GLOBALS->graphicsEditAnimation = 0;
    GLOBALS->graphicsEditFrame = 0;
    GLOBALS->graphicsPartX = 0;
    GLOBALS->graphicsPartY = 0;
    GLOBALS->graphicsPartWidth = 0;
    GLOBALS->graphicsPartHeight = 0;
    GLOBALS->unknown07 = 0;
    GLOBALS->unknown60 = 0;
    DEFAULTS->unknown18 = 0;
    DEFAULTS->graphicsLastTool = 1;
    GLOBALS->graphicsEditColor = 0;
    GLOBALS->graphicsColorPage = 0;
}
