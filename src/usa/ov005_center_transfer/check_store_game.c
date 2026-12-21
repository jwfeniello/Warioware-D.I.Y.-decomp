#include "wwdiy/center.h"
#define GAME_SIZE 0x10000
extern SceneCallback gNoCallback;
extern CenterWork *gCenterWork;
int IsReceivedCreationValid(CenterScene *, int kind);
void MarkStoreGameOutOfStock(CenterScene *);

/* Last request step of receiving from the store: checks the unpacked game;
 * a bad one is "Out of Stock". */
void CheckStoreGame(CenterScene *scene) {
    int size;
    int bad;

    size = scene->transferSize;
    bad = 0;
    if ((size == 0) || (size != GAME_SIZE)) {
        bad = 1;
    } else if (IsReceivedCreationValid(scene, SAVE_KIND_GAME) == 0) {
        bad = 1;
    }
    if (bad != 0) {
        gCenterWork->failed = 1;
        MarkStoreGameOutOfStock(scene);
    }
    scene->requestStep = gNoCallback;
}
