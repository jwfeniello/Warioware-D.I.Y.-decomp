/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MakeGameSortKey ov005_021efea0_usa_PackTransferCharacterIndices_v0
/* NAMES END */
#include "wwdiy/center.h"
/* The scene's sort table, loaded from Center_Sort.txt. */
struct SortTable {
    u8 scene[0x2528];
    short *characters;             /* 0x2528 the characters in sorting order */
    unsigned size;                 /* 0x252C in bytes */
};

/* Turns the eight characters of a game's sort name into its sort key, in
 * place: each pair of characters becomes a word of their places (1-based) in
 * the sort table, and everything after the end of the name becomes 0. */
extern "C" void MakeGameSortKey(SortTable *scene, short *name) {
    short *characters = scene->characters;
    unsigned size = *(volatile unsigned *)&scene->size;
    int ended = 0;
    for (unsigned i = 0; i < 8; i += 2) {
        short pair[2];
        pair[0] = name[i];
        pair[1] = name[i + 1];
        if (!ended && pair[0]) {
            int j;
            unsigned k;
            unsigned places[2];
            for (j = 0; j < 2; j++) {
                if (!pair[j])
                    places[j] = 0;
                else {
                    k = 0;
                    for (; k < size / 2; k++) {
                        if (pair[j] == characters[k])
                            break;
                    }
                    places[j] = k + 1;
                }
            }
            ((unsigned *)name)[i / 2] = (places[0] << 16) | places[1];
        } else {
            ((unsigned *)name)[i / 2] = 0;
            ended = 1;
        }
    }
}
