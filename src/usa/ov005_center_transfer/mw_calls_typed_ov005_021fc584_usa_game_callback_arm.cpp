/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartShelfSave ov005_021fc584_usa_game_callback
#define StartSaveJob target_0203a2dc
#define IsInStore target_021ea9f4
/* NAMES END */
#include "wwdiy/center_exchange.h"
class Owner;
typedef void (Owner::*Callback)();
extern "C" int IsInStore(CenterScene *);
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
