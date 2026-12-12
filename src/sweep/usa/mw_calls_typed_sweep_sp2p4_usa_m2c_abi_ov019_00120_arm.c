/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateButtonWithSound ov019_021f0008_usa_m2c_abi_sweep_sp2p4_natural
#define HandleEditorButtonRelease ov019_021f0064_usa_m2c_abi_sweep_sp2p4_natural
#define HandleEditorButtonPress ov019_021f019c_usa_m2c_abi_sweep_sp2p4_byte
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define DynamicCast target_020b6384
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

M2C_UNK SetEntryAnimation();
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c0588;
u32 PlaySoundEffect();
void * DynamicCast();

void ActivateButtonWithSound(s32 arg0, void *arg1) {
    void *var_r1;

    var_r1 = arg1;
    if (var_r1 != NULL) {
        var_r1 = DynamicCast(var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 1);
    }
    PlaySoundEffect(arg0 + 0x29D8, 0xD9);
}

u32 HandleEditorButtonRelease(s32 arg0, void *arg1) {
    u32 temp_r0;
    void *var_r1;

    var_r1 = arg1;
    temp_r0 = (u32) (M2C_FIELD(var_r1, u8 *, 0x21) << 0x19) >> 0x1F;
    if (temp_r0 == 0) {
        return temp_r0;
    }
    if (var_r1 != NULL) {
        var_r1 = DynamicCast(var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 0);
    }
    return PlaySoundEffect(arg0 + 0x29D8, 0xDA);
}

u32 HandleEditorButtonPress(void *arg0, void *arg1) {
    u32 temp_r0;
    void *var_r1;

    var_r1 = arg1;
    temp_r0 = (u32) (M2C_FIELD(arg0, u8 *, 0x1DC89) << 0x19) >> 0x1F;
    if (temp_r0 != 0) {
        return temp_r0;
    }
    if (var_r1 != NULL) {
        var_r1 = DynamicCast(var_r1, &target_020c0544, &target_020c0588, -1);
    }
    if (var_r1 != NULL) {
        SetEntryAnimation(var_r1, 0, 1);
    }
    return PlaySoundEffect(((void *)arg0) + 0x29D8, 0xD9);
}

