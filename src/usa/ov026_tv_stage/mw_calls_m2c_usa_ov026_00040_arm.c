/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateTvSignalIcon ov026_021ec804_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define gPlayMode target_021a2c38
/* NAMES END */
#include "wwdiy/tv_stage.h"

extern int SetSpriteAnimationIndex();
extern int GetTransferContext_020263b8();
int Transfer_GetWord31A4();

/* PLAY_MODE_7 (a game received over local wireless): shows the strength of
 * the link, 0 to 3 bars, in the corner of the top screen. Every phase of the
 * stage calls it each frame. */
void UpdateTvSignalIcon(TvStage *stage) {
    if (gPlayMode != PLAY_MODE_7) {
        return;
    }
    GetTransferContext_020263b8();
    SetSpriteAnimationIndex(stage->signal.image, (short)(TV_SIGNAL_NONE - Transfer_GetWord31A4()));
}
