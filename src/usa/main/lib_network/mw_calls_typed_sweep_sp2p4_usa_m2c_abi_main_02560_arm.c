/* GameSpy GP: whether a profile still has any use. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gpiCanFreeProfile main_02067394_usa_m2c_abi_sweep_sp2p4_natural
/* NAMES END */
#include "wwdiy/gamespy.h"

#define NULL 0

/* Nothing is known of it but the id. */
int gpiCanFreeProfile(GPIProfile *profile)
{
    if (profile != NULL && profile->cache == NULL && profile->buddyStatus == NULL &&
        profile->buddyStatusInfo == NULL && profile->peerSig == NULL &&
        profile->authSig == NULL)
        return 1;
    return 0;
}
