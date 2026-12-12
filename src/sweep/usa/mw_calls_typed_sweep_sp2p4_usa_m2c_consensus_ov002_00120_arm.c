/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsMenuUnlockFlagSet ov002_021e9774_usa_m2c_consensus_sweep_sp2p4_natural
#define gSaveManager target_021a2d24
#define IsItemRowObtained target_02029620
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

extern s32 gSaveManager;
s32 IsItemRowObtained(void *, s32, s32);

s32 IsMenuUnlockFlagSet(void *arg0, s32 arg1) {
    if ((arg1 >= 0) && (arg1 <= 4)) {
        return IsItemRowObtained(&gSaveManager, 0, arg1);
    }
    return 1;
}

