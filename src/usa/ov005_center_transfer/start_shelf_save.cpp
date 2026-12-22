#include "wwdiy/center_exchange.h"
#include "wwdiy/decls/ov005_center_transfer.h"
class Owner;
typedef void (Owner::*Callback)();
extern "C" void StartSaveJob(void *, int job);

/* Starts the saving window's animation and the job that writes the shelf of
 * savingKind to the card (StartSaveJob 8, 15 and 22). */
extern "C" void StartShelfSave(CenterScene *scene) {
    int job = 8;
    switch (scene->savingKind) {
    case SAVE_KIND_GAME: break;
    case SAVE_KIND_RECORD: job = 15; break;
    case SAVE_KIND_COMIC: job = 22; break;
    }
    unsigned char *base = (unsigned char *)scene;
    StartSaveJob(IsInStore(scene) ? base + 0x278e0 /* savingWindowB */
                                                    : base + 0x27750 /* savingWindow */, job);
    *(Callback *)&scene->requestStep = 0;
}
