#include "wwdiy/multiplayer_calls.h"

/* Where the game's own data begins in the beacon of a found parent, after
 * the session key (MpMgr.sessionValue). */
#define MP_PARENT_GAME_DATA 0x54

/* Child: the game data in the beacon of found parent `index` (in the Center
 * the player's name), 0 if there is no such parent. */
unsigned char *GetMpParentGameData(MpMgr *session, unsigned index)
{
    MpFoundParent *parent;

    if (index >= MP_MAX_FOUND_PARENTS) {
        MpAssertFailed(0x16BA);
    }
    if (index < session->foundParentSlots) {
        parent = &session->foundParents[index];
        if (parent->timer > MP_PARENT_FADING_FRAMES) {
            return (unsigned char *)parent + MP_PARENT_GAME_DATA;
        }
    }
    return 0;
}
