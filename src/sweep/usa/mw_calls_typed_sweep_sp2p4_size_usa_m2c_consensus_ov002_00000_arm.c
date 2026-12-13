/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEntryIfAvailable ov002_021e2348_usa_m2c_consensus_sweep_sp2p4_byte_s
#define PlayEntrySoundEffect_021e66b0 target_021e66b0
#define SelectStage target_021e9494
/* NAMES END */
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/shop.h"

extern s32 gShopSlot;
void PlayEntrySoundEffect_021e66b0(ShopScene *, MenuSprite *, s32);
void SelectStage(ShopScene *, s32);

/* Callback of a stage tile: selects the stage when it is not the selected
 * one and is available, and plays the sound. */
void SelectEntryIfAvailable(ShopScene *scene, MenuSprite *tile) {
    u8 stage;

    stage = tile->id;
    if ((gShopSlot != stage) && (scene->stageAvailable[stage] != 0)) {
        SelectStage(scene, (s32) stage);
        PlayEntrySoundEffect_021e66b0(scene, tile, 0);
    }
}
