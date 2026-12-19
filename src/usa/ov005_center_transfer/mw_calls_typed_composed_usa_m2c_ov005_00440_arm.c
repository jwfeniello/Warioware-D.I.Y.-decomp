/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackChallengeGame ov005_021f2424_usa_m2c_composed
#define GetSendBuffer target_0220298c
#define SetCreationHeaderChecksum target_0202d8dc
#define SetCreationBodyChecksum target_0202d914
#define PackCreation target_0220348c
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_RequestOperationCEnabled target_020267d0
/* NAMES END */
#include "wwdiy/center.h"
void SetCreationHeaderChecksum();
void SetCreationBodyChecksum();
void PackCreation();
extern SceneCallback gCenterSteps[];
int GetTransferContext_020263b8();
int Transfer_RequestOperationCEnabled();
int GetSendBuffer();

/* First request step of a challenge entry: sets the game's checksums and
 * starts packing it into transferBuffer on a thread. */
void PackChallengeGame(CenterScene *scene) {
    struct {
        int size;
    } frame;

    int game;
    int unavailable;

    if (Transfer_RequestOperationCEnabled(GetTransferContext_020263b8(), 1) == 0) {
        unavailable = 1;
    } else {
        unavailable = 0;
    }
    if (unavailable != 0) {
        return;
    }
    game = GetSendBuffer(scene, SAVE_KIND_GAME, 0);
    SetCreationHeaderChecksum();
    SetCreationBodyChecksum(game);
    frame.size = 0;
    PackCreation(scene, GetSendBuffer(scene, SAVE_KIND_GAME, &frame.size), frame.size);
    scene->requestStep = gCenterSteps[CENTER_STEP_UPLOAD_CHALLENGE_GAME];
}
