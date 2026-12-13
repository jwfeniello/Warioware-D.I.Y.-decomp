/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsStageItemRowObtained ov002_021e9774_usa_m2c_consensus_sweep_sp2p4_natural
#define IsItemRowObtained target_02029620
#define gSaveManager target_021a2d24
/* NAMES END */
typedef int s32;

extern s32 gSaveManager;
s32 IsItemRowObtained(void *, s32, s32);

/* For stages 0-4, whether every built-in game of item row `stage` is
 * obtained (IsItemRowObtained, kind 0 = games); 1 for the other stages.
 * OpenRecordTileMenu uses it for stages in state 2. */
s32 IsStageItemRowObtained(void *scene, s32 stage) {
    if ((stage >= 0) && (stage <= 4)) {
        return IsItemRowObtained(&gSaveManager, 0, stage);
    }
    return 1;
}
