#include "wwdiy/tv_stage.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_menu_ui.h"
#include "wwdiy/decls/main_system.h"

extern int ShowTvSet();

/* onGameOver (slot 70): the game over music; the set is shown once more for
 * TvStage_UpdateGameOver, which switches the television off. */
void TvStage_OnGameOver(TvStage *stage) {
    int series;

    if (IsSaveFlag2ClearOrEditLocked() != 0) {
        series = stage->series;
        switch (series) {
        case TV_SERIES_DIY:
            PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_GAME_OVER);
            break;
        case TV_SERIES_DIAMOND:
            PlaySoundIfEnabled(stage->play.music, TV_MUSIC2_GAME_OVER);
            break;
        case TV_SERIES_MIX:
            PlaySoundIfEnabled(stage->play.music, TV_MUSIC3_GAME_OVER);
            break;
        default:
            PlaySoundIfEnabled(stage->play.music, TV_MUSIC1_GAME_OVER);
            break;
        }
    }
    ShowTvSet(stage);
    SetControlVisibility(&stage->play.stepList, 1);
    stage->gameOverSettled = 0;
    stage->messageState = TV_MESSAGE_WAITING;
}
