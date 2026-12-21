#include "wwdiy/center_exchange.h"
typedef unsigned int u32;
extern u32 ClearLinkError(CenterScene *);
extern unsigned char gMpMgr[];
extern void StopSoundEffect();
extern void EndMpParentSession(u32 session);  /* stops being a host */
extern void EndMpChildSession(u32 session);      /* stops being a child */
extern void StartPartnerSearch(CenterScene *);

/* Cancelled, refused or failed: leaves the session and starts the partner
 * search again. */
void RestartPartnerSearch(CenterScene *scene) {
    unsigned char host;
    u32 session;
    host = scene->isHost;
    session = *(u32 *)(((u32)gMpMgr));
    if ((host != 0)) {
        EndMpParentSession(session);
    } else {
        EndMpChildSession(session);
    }
    ClearLinkError(scene);
    StopSoundEffect(scene->soundA, 15);
    StartPartnerSearch(scene);
    return;
}
