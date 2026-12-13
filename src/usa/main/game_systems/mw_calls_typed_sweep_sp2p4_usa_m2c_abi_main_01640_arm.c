/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonAndPlaySound main_02037bd4_usa_m2c_abi_sweep_sp2p4_natural
#define PlaySoundEffect target_02005ba4
#define SetEntryAnimation target_02011960
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK PlaySoundEffect();
M2C_UNK SetEntryAnimation();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
void * DynamicCast();

void ActivateButtonAndPlaySound(s32 arg0, void *arg1, u8 arg2, M2C_UNK arg3, s32 arg4) {
    s16 temp_r2;
    void *temp_r4;
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = DynamicCast(var_r1, &target_020c0544, &target_020c0588, -1);
    }
    temp_r4 = M2C_FIELD(var_r1, void **, 4);
    SetEntryAnimation(var_r1, arg2, arg3);
    temp_r2 = M2C_FIELD(temp_r4, s16 *, 0x14);
    if (temp_r2 == -1) {
        return;
    }
    PlaySoundEffect(arg0 + 0x120, (s16) (temp_r2 + arg4));
}

