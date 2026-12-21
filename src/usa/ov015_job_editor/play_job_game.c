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
