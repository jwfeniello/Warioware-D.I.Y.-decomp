/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PlayJobGame ov015_021e0e1c_usa_refined
#define RequestSceneMode target_02002298
#define gPlayMaxLives target_021a2c44
#define gPlayTempo target_020c0b70
#define gPlayGame target_021a2c54
#define gPlayHighScores target_021a2c6c
#define gPlayHighScoreCount target_021a2c70
#define gPlaySet target_021a2c78
#define gPlayRoundRule target_021a2c80
#define gPlayList target_020c0b74
#define gPlayListLength target_021a2cac
#define gPlayMode target_021a2c38
/* NAMES END */
#include "wwdiy/job_editor.h"
#include "wwdiy/microgame_play.h"

/* Byte 0xD3 is set while the job is being saved (SaveJob); meaning
 * unknown. Declared as a word: as a byte array the retail register use
 * changes. */
extern int target_0219f010;
void RequestSceneMode(void *manager, int mode);

/* JOB_CB_PLAY, run when the screen has faded out after the play button:
 * requests the microgame play scene (JOB_MODE_PLAY) with play mode 3 at
 * tempo 120, no game list and no high scores. */
void PlayJobGame(JobEditor *editor) {
    RequestSceneMode(editor->base.manager, JOB_MODE_PLAY);
    gPlayMaxLives = 0;
    gPlayTempo = PLAY_TEMPO_BASE;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMode = PLAY_MODE_THREE;
    *((signed char *)&target_0219f010 + 0xD3) = 0;
}
