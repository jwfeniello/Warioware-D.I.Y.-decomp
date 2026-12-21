typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef signed char s8;
#include "wwdiy/shop.h"

extern s32 gPlayTempo;
extern s32 gPlayList;
extern s32 gPlayMode;
extern s32 gPlayMaxLives;
extern s32 gPlayGame;
extern s32 gPlayHighScores;
extern s32 gPlayHighScoreCount;
extern s32 gPlaySet;
extern s32 gPlayRoundRule;
extern s32 gPlayListLength;
s32 FX_Inv();

/* The value of entry `rank` of the second rank table of `kind`, or -1 when
 * the entry is empty. */
s32 GetRankedRecordValue2E315(s32 scene, s32 kind, s32 rank) {
    s32 entry;

    /* Integer arithmetic on the scene and byte offsets of the fields
     * (builtinRanks = scene + 0x2E314), as the matched code was compiled;
     * &scene->builtinRanks[kind][rank] compiles differently. */
    entry = (rank * 0x30) + ((kind * 0x1E0) + scene);
    if (*(s8 *)(entry + 0x2E315) != -1) {          /* .index */
        return (s32) *(u16 *)(entry + 0x2E316);    /* .value */
    }
    return -1;
}

/* The same for the first rank table. */
s32 GetRankedRecordValue2DD75(s32 scene, s32 kind, s32 rank) {
    s32 entry;

    /* Integer arithmetic on the scene and byte offsets of the fields
     * (ownRanks = scene + 0x2DD74), as the matched code was compiled;
     * &scene->ownRanks[kind][rank] compiles differently. */
    entry = (rank * 0x30) + ((kind * 0x1E0) + scene);
    if (*(s8 *)(entry + 0x2DD75) != -1) {          /* .index */
        return (s32) *(u16 *)(entry + 0x2DD76);    /* .value */
    }
    return -1;
}

/* Clamps *value to [min, max]. */
void ClampInt_021eaaec(s32 *value, s32 min, s32 max) {
    if ((s32) *value < min) {
        *value = min;
    }
    if ((s32) *value > max) {
        *value = max;
    }
}

/* Writes the zoom to main screen words 0x94-0xA0, probably the BG affine
 * matrix (a scale with no rotation: the diagonal gets the converted zoom,
 * the other two 0). */
void SetMenuZoomScale(ShopScene *scene) {
    s32 scale;

    scale = FX_Inv(scene->zoom);
    SHOP_SCREEN_WORD(0x94) = scale;
    SHOP_SCREEN_WORD(0x98) = 0;
    SHOP_SCREEN_WORD(0x9C) = 0;
    SHOP_SCREEN_WORD(0xA0) = scale;
}

/* Resets the play settings (wwdiy/microgame_play.h globals) to their
 * defaults: tempo 120, four lives, nothing chosen. */
void ResetPlaySettings(void) {
    gPlayMode = 0;
    gPlayGame = 0;
    gPlayHighScores = 0;
    gPlayHighScoreCount = 0;
    gPlaySet = 0;
    gPlayRoundRule = 0;
    gPlayTempo = 0x78;
    gPlayList = 0;
    gPlayListLength = 0;
    gPlayMaxLives = 4;
}
