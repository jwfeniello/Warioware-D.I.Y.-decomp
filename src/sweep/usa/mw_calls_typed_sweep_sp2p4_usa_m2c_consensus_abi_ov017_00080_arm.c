/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndStopSound ov017_021eb6fc_usa_m2c_consensus_abi_sweep_sp2p4_byte
#define DynamicCast target_020b6384
#define StopSoundHandle_02005be0 target_02005be0
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern s32 target_020c0544;
extern s32 target_020c0588;
s32 DynamicCast(s32 *, M2C_UNK *, M2C_UNK *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetEntryAnimation(void *, s32, s32);

void ResetButtonAndStopSound(void *arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = (void *) DynamicCast((s32 *) var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 0);
    }
    M2C_FIELD(arg0, s32 *, 0x1DDE8) = 0;
    M2C_FIELD(arg0, s32 *, 0x1DDE4) = 0;
    StopSoundHandle_02005be0(((void *)arg0) + 0x2B84, 0);
}

