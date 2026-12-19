/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FindOwnedStoreGames ov005_021f007c_usa_ghidra
#define IsInCatalog target_02202ae0
/* NAMES END */
#include "wwdiy/center.h"
extern int IsInCatalog();

/* Sets owned[i] for each ready game of a store shelf that the player already
 * has on a shelf. */
void FindOwnedStoreGames(CenterScene *scene, unsigned char *headers,
                                   unsigned char *states, unsigned char *owned, int count)
{
    int found;
    int i;

    for (i = 0; i < count; i = i + 1) {
        owned[i] = 0;
        if (states[i] == CENTER_GAME_READY) {
            found = IsInCatalog(scene, SAVE_KIND_GAME, headers + i * SAVE_HEADER_SIZE, 0);
            owned[i] = (char)found;
        }
    }
    return;
}
