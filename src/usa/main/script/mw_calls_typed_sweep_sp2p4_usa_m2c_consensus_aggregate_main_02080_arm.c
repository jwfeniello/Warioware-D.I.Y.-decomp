/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSceneIfScriptReady main_0204e800_usa_m2c_consensus_sweep_sp2p4_aggregate
#define ResetAndConfigureSceneEntrySprites main_0204eacc_usa_m2c_consensus_sweep_sp2p4_aggregate
#define gNoCallback target_020bfc00
#define gTutorialScript target_021cc990
#define IsTutorialScriptDone target_02034e88
#define ReturnToPreviousScene target_020022b0
#define EndTutorialScript target_02046dc0
#define ConfigureSceneEntrySprites target_0204eee8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

typedef struct { u32 word[2]; } Copy2;
extern M2C_UNK gNoCallback;
extern M2C_UNK gTutorialScript;
s32 IsTutorialScriptDone(void *);
void ReturnToPreviousScene(void *);
void EndTutorialScript(void *);
void ConfigureSceneEntrySprites(void *, s32, u32, u32);

void ResetSceneIfScriptReady(void *arg0) {
    if (IsTutorialScriptDone(&gTutorialScript) == 0) {
        return;
    }
    EndTutorialScript(arg0 + 0xBD50);
    ReturnToPreviousScene(M2C_FIELD(arg0, void **, 0x10));
    M2C_FIELD(arg0, Copy2 *, 0x94) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
}

void ResetAndConfigureSceneEntrySprites(void *arg0, void *arg1) {
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&gNoCallback, const Copy2 *, 0x0);
    ConfigureSceneEntrySprites(arg0, (s32) M2C_FIELD(arg1, u8 *, 0xBC), 0U, 1U);
}

