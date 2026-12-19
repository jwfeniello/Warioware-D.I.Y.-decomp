/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartPartnerSearch ov005_021fdb5c_usa_register_args
#define ClearLinkError target_021ff934
#define gMpMgr target_021a2b34
#define StopSoundEffect target_02005bb0
#define RequestChannelClose_0201dd94 target_0201dd94
#define RequestChannelTransition target_0201def8
#define StartPartnerSearch target_021fd478
/* NAMES END */
#include "wwdiy/center_exchange.h"
typedef unsigned int u32;
extern u32 ClearLinkError(CenterScene *);
extern unsigned char gMpMgr[];
extern void StopSoundEffect();
extern void RequestChannelClose_0201dd94(u32 session);  /* stops being a host */
extern void RequestChannelTransition(u32 session);      /* stops being a child */
extern void StartPartnerSearch(CenterScene *);

/* Cancelled, refused or failed: leaves the session and starts the partner
 * search again. */
void RestartPartnerSearch(CenterScene *scene) {
    unsigned char host;
    u32 session;
    host = scene->isHost;
    session = *(u32 *)(((u32)gMpMgr));
    if ((host != 0)) {
        RequestChannelClose_0201dd94(session);
    } else {
        RequestChannelTransition(session);
    }
    ClearLinkError(scene);
    StopSoundEffect(scene->soundA, 15);
    StartPartnerSearch(scene);
    return;
}
