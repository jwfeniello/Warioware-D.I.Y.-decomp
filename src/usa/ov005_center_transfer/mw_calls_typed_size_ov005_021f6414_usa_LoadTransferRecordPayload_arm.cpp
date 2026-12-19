/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnpackStoreGame ov005_021f6414_usa_LoadTransferRecordPayload
#define GetReceiveBuffer target_02202904
#define CopyPackedCreation target_02203508
#define UnpackCreation target_022034c8
/* NAMES END */
#include "wwdiy/center.h"
/* A Big Name's file: the game, then the bio (the portrait and text). */
#define GAME_SIZE 0x10000
#define BIO_SIZE 0x11f4
extern "C" {
extern CenterWork *gCenterWork;
void *GetReceiveBuffer(CenterScene *, int kind, int *size);
void CopyPackedCreation(CenterScene *, void *, int size, int offset),
    UnpackCreation(CenterScene *, void *, int size, int offset);
extern SceneCallback gCenterSteps2[];
}

/* Request step: the game is downloaded; unpacks it on a thread (or copies
 * it when the file has the unpacked size). */
extern "C" void UnpackStoreGame(CenterScene *scene) {
    int size = 0;
    void *game = GetReceiveBuffer(scene, SAVE_KIND_GAME, &size);
    int unpackedSize = 0, offset = 0;
    switch (gCenterWork->store.tab) {
    case CENTER_TAB_THEMES:
        unpackedSize = GAME_SIZE;
        break;
    case CENTER_TAB_WEEKLY:
        unpackedSize = GAME_SIZE;
        break;
    case CENTER_TAB_BIG_NAMES:
        unpackedSize = GAME_SIZE + BIO_SIZE;
        offset = BIO_SIZE;
        break;
    }
    if (unpackedSize == gCenterWork->store.gameFile.size)
        CopyPackedCreation(scene, game, size, offset);
    else
        UnpackCreation(scene, game, size, offset);
    scene->requestStep = gCenterSteps2[CENTER_STEP_CHECK_STORE_GAME - 512];
}
