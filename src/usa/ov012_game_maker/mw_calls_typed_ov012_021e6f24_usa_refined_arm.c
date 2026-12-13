/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMakerTestPlay ov012_021e6f24_usa_refined
#define gPlayTempo target_020c0b70
#define gPlayList target_020c0b74
#define gPlayMode target_021a2c38
#define gPlayMaxLives target_021a2c44
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayListLength target_021a2cac
#define RequestSceneMode target_02002298
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"

/* Declared here and in this order (wwdiy/microgame_play.h declares the
 * play globals): the order of the declarations decides the order of the
 * literal pool and the registers. data_0219f010 is declared as a word and
 * its byte written through a cast; as a byte array its address is loaded
 * earlier and the code differs. */
extern s32 target_0219f010;
extern s32 gPlayTempo;
extern s32 gPlayList;
extern s32 gPlayMode;
extern s32 gPlayMaxLives;
extern s32 gPlayGame;
extern s32 gPlayHighScores;
extern s32 gPlayHighScoreCount;
extern s32 gPlaySet;
extern s32 gPlayRoundRule;
extern s32 gPlayListLength;
void RequestSceneMode(void *manager, s32 mode);

/* The tempo a session starts at, and PlayMode 3 (three games, tempo + 60
 * after each), from wwdiy/microgame_play.h. */
#define PLAY_START_TEMPO 120
#define PLAY_MODE_THREE 3

/* Callback of the test play button once the screen has faded out
 * (MAKER_CB_TEST_PLAY): opens microgame play (scene 0x13) in
 * PLAY_MODE_THREE at the start tempo, with every other play setting
 * cleared, and clears the system busy byte. */
void StartMakerTestPlay(MicrogameMaker *scene) {
    RequestSceneMode(scene->base.manager, MAKER_SCENE_TEST_PLAY);
    gPlayMaxLives = 0;
    gPlayTempo = PLAY_START_TEMPO;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMode = PLAY_MODE_THREE;
    ((u8 *)&target_0219f010)[MAKER_SYSTEM_BUSY] = 0;
}
