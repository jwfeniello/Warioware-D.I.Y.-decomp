/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateDelayedSound ov005_02201d80_usa_m2c_records_members_sweep_sp2p4_natural
#define UpdateCasePreview ov005_022022e4_usa_m2c_records_members_sweep_sp2p4_natural
#define gSaveWorkBuffer target_021a5d24
#define gSaveManager target_021a2d24
#define UpdateSaveLoad target_0202c054
#define IsShelfEntryInSlot target_02040094
#define IsWindowOpen target_02202b54
#define PlaySoundEffect target_02005ba4
#define CopyRecordPreviewTiles target_02042790
#define ShowCaseTurnButton target_02201cac
#define DrawCase target_02202018
#define PreviewCreation target_022021d4
/* NAMES END */
#include "wwdiy/center_exchange.h"
extern int gSaveManager;
extern int gSaveWorkBuffer;
int UpdateSaveLoad(int *, int *);              /* 1 once the creation is loaded */
int IsShelfEntryInSlot(Shelf *, int slot);
int IsWindowOpen(CenterScene *);     /* the window is open */
void PlaySoundEffect(void *, int);
void CopyRecordPreviewTiles(CreationCase *, int *); /* draws the game's title screen on the case */
void ShowCaseTurnButton(CenterScene *, int shown, int atOnce);
void DrawCase(CenterScene *);
void PreviewCreation(CenterScene *, int kind, int slot, unsigned int source);

/* Every frame: counts down to the sound of PlayCenterSoundLater. */
void UpdateDelayedSound(CenterScene *scene) {
    int delay;
    int left;

    if ((scene->delayedSoundNeedsWindow != 0) && (IsWindowOpen(scene) == 0)) {
        return;
    }
    delay = scene->soundDelay;
    if (delay <= 0) {
        return;
    }
    left = delay - 1;
    scene->soundDelay = left;
    if (left != 0) {
        return;
    }
    PlaySoundEffect(scene->soundB, scene->delayedSound);
}

/* Every frame: moves the loading of the product shown on the top screen on.
 * When a load has ended, the one asked for meanwhile starts; the case is drawn
 * a frame after ShowCase asked for it; and once the product is loaded and the
 * case has settled (thumbnailDelay), a game's title screen is drawn on it and
 * the button that turns the case over appears. */
void UpdateCasePreview(CenterScene *scene) {
    int wait;
    int slot;
    unsigned int delay;
    unsigned int queued;
    unsigned int source;

    delay = scene->thumbnailDelay;
    if (delay != 0) {
        scene->thumbnailDelay = delay - 1;
    }
    if ((scene->caseLoading == 0) && (scene->saveIdle == 0)) {
        if (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) != 0) {
            scene->saveIdle = 1;
        }
    }
    if ((scene->caseLoading != 0) && (UpdateSaveLoad(&gSaveManager, &gSaveWorkBuffer) != 0)) {
        scene->caseLoading = 0;
        scene->saveIdle = 1;
        queued = scene->queuedKind;
        if (queued != SAVE_KINDS) {
            PreviewCreation(scene, (int) queued, scene->queuedSlot, scene->queuedSource);
            scene->queuedKind = SAVE_KINDS;
        }
    }
    if (scene->casePending != 0) {
        wait = scene->caseWait;
        if (wait < 1) {
            scene->caseWait = wait + 1;
        } else {
            scene->casePending = 0;
            DrawCase(scene);
        }
    }
    if (scene->saveIdle != 0) {
        source = scene->thumbnailSource;
        if (source != 0) {
            if (scene->thumbnailDelay != 0) {
                return;
            }
            CopyRecordPreviewTiles(&scene->packageCase, (int *) source);
            if (((unsigned int) (scene->shelf.list.flags << 0x1C) >> 0x1F) != 0) {
                slot = scene->shelf.selected;
                if ((slot >= 0) && (scene->shelfActive != 0) && ((scene->stocking == 0) || (IsShelfEntryInSlot(&scene->shelf, slot) == 0))) {
                    ShowCaseTurnButton(scene, 1, 0);
                }
            }
            scene->thumbnailSource = 0;
        }
    }
}
