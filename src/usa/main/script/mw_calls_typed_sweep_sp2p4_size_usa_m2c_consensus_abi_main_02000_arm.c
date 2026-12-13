/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptResetVariableSlot main_02049868_usa_m2c_consensus_abi_sweep_sp2p4_natural_s
#define gMusicEditTrack target_021a2c48
#define gTutorialScript target_021cc990
#define ResolveScriptVariableOperandU8 target_0204c6d4
#define GetScriptVariableSlot target_02048db8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 gMusicEditTrack;
extern s32 gTutorialScript;
extern u32 target_021cc99c;
u8 ResolveScriptVariableOperandU8(void **, u8 *, u32 *);
void * GetScriptVariableSlot(M2C_UNK *, u32);

s32 ScriptResetVariableSlot(void *arg0) {
    u8 sp0;
    void *temp_r0;

    sp0 = 0;
    ResolveScriptVariableOperandU8((void **) arg0, &sp0, &target_021cc99c);
    if ((u32) sp0 < 8U) {
        temp_r0 = GetScriptVariableSlot(&gTutorialScript, (u32) sp0);
        if (temp_r0 != NULL) {
            M2C_FIELD(temp_r0, s32 *, 0) = 0;
            M2C_FIELD(temp_r0, s32 *, 4) = (s32) gMusicEditTrack;
        }
    }
    return 1;
}

