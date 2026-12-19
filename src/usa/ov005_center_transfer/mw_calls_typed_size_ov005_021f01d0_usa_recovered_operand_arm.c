/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CheckStoreGames ov005_021f01d0_usa_recovered_operand
#define IsCreationHeaderChecksumValid target_0202d95c_a2
#define IsCreationHeaderValid target_0202da58_a1
#define IsInCatalog target_02202ae0_a4
#define ClearGameSortKey target_021efe84_a2
#define MakeGameSortKey target_021efea0_a2
#define IsPackedDateReached target_02201554_a2
#define IsPackedDateNotPassed target_02201664_a2
/* NAMES END */
#include "wwdiy/center.h"
typedef int bool;
#define true 1
#define false 0

extern int IsCreationHeaderChecksumValid(CreationHeader *, void *);
extern int IsCreationHeaderValid(CreationHeader *);
extern int IsInCatalog(CenterScene *, int kind, CreationHeader *, unsigned int *);
extern void ClearGameSortKey(int, int);
extern void MakeGameSortKey(CenterScene *, int);
extern int IsPackedDateReached(int, int);
extern int IsPackedDateNotPassed(int, int);

/* Checks games from..to-1 of a downloaded store list: a game is ready when
 * its date has come (`dates`, null for none), its last day has not passed
 * (`lastDays`) and its header is valid, else it is out of stock. Also marks
 * the games the player has and makes the sort keys from the names
 * (`sortKeys`, null for the themes). The date checks are the two helpers'
 * probable meaning. */
void CheckStoreGames(CenterScene *scene, int from, int to, signed char *states,
                                    signed char *owned, int headers, signed char *sortKeys,
                                    signed char *dates, signed char *lastDays)
{
    bool bad;
    bool valid;
    CreationHeader *header;
    int result;

    for (; from < to; from = from + 1) {
        owned[from] = 0;
        bad = false;
        if (dates != 0) bad = (IsPackedDateReached((int)scene, (int)(dates + from * 3)) == 0);
        if (((!bad) && (lastDays != (signed char *)0x0)) &&
            (IsPackedDateNotPassed((int)scene, (int)(lastDays + from * 3)) == 0)) {
            bad = true;
        }
        if (!bad) {
            valid = false;
            header = (CreationHeader *)(headers + from * SAVE_HEADER_SIZE);
            result = IsCreationHeaderValid(header);
            if ((result != 0) &&
                (result = IsCreationHeaderChecksumValid(header, scene->checksumWork), result != 0)) {
                valid = true;
            }
            if (!valid) {
                bad = true;
            }
        }
        if (sortKeys != (signed char *)0x0) {
            if (bad) {
                ClearGameSortKey((int)scene, (int)(sortKeys + from * 0x10));
            }
            else {
                MakeGameSortKey(scene, (int)(sortKeys + from * 0x10));
            }
        }
        if (bad) {
            states[from] = CENTER_GAME_OUT_OF_STOCK;
        }
        else {
            states[from] = CENTER_GAME_READY;
            result = IsInCatalog(scene, SAVE_KIND_GAME,
                                            (CreationHeader *)(headers + from * SAVE_HEADER_SIZE),
                                            (unsigned int *)0x0);
            owned[from] = (signed char)result;
        }
    }
    return;
}
