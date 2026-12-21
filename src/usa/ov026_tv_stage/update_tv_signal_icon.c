#include "wwdiy/tv_stage.h"

extern int SetSpriteAnimationIndex();
extern int GetTransferHolder();
int Transfer_GetLinkLevel();

/* PLAY_MODE_7 (a game received over local wireless): shows the strength of
 * the link, 0 to 3 bars, in the corner of the top screen. Every phase of the
 * stage calls it each frame. */
void UpdateTvSignalIcon(TvStage *stage) {
    if (gPlayMode != PLAY_MODE_7) {
        return;
    }
    GetTransferHolder();
    SetSpriteAnimationIndex(stage->signal.image, (short)(TV_SIGNAL_NONE - Transfer_GetLinkLevel()));
}
