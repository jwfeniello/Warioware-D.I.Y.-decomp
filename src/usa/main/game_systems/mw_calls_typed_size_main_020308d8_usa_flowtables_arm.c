/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AreGamesEqual main_020308d8_usa_flowtables
/* NAMES END */
#include "wwdiy/microgame.h"

typedef int s32;
#define NULL 0

/* Returns 1 when the games `a` and `b` are byte for byte the same over
 * GAME_SIZE bytes; 0 if they differ or `b` is null. */
s32 AreGamesEqual(u8 *a, u8 *b) {
    s32 i;
    u8 *left;
    u8 *right;
    u8 leftByte;
    u8 rightByte;

    left = a;
    right = b;
    if (right == NULL) {
        return 0;
    }
    for (i = 0; i < GAME_SIZE; i += 1) {
        rightByte = *right;
        right += 1;
        leftByte = *left;
        left += 1;
        if (rightByte != leftByte) {
            return 0;
        }
    }
    return 1;
}
