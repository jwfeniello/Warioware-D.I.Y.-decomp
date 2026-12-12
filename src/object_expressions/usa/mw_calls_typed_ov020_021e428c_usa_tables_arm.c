/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSceneVariantSoundEnabled ov020_021e428c_usa_tables
/* NAMES END */
#include "wwdiy/microgame_play.h"
#include "wwdiy/save.h"

/* data_ov020_021e763c: one byte per SaveManagerHigh.unknown28b54 value;
 * the scene's init (021df314) also clears two sound ids of the scene in
 * PLAY_MODE_SLOT_8 when the byte is 0. */
#define gSlot8ResultTable target_021e763c
extern unsigned char gSlot8ResultTable[];
extern SaveManagerHigh gSaveManagerHigh;

/* Returns 1, except in PLAY_MODE_SLOT_8 where it returns whether the byte
 * of data_ov020_021e763c for SaveManagerHigh.unknown28b54 is set.
 * GetSceneVariantSoundFlag returns runtime.won when this holds, else 1. */
int IsSceneVariantSoundEnabled(void) {
    if (gPlayMode != PLAY_MODE_SLOT_8) {
        return 1;
    }
    if (gSlot8ResultTable[gSaveManagerHigh.unknown28b54] != 0) {
        return 1;
    }
    return 0;
}
