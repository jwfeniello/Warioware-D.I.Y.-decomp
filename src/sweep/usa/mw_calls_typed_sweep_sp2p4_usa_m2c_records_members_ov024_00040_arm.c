/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneScrollOffset_021ef5f8 ov024_021ef5f8_usa_m2c_records_members_sweep_sp2p4_natural
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

struct Data_func_ov024_021ef5f8_arg0 {
    u8 padding_0[280392];
    s32 field_44748;
    u32 field_4474c;
    u32 field_44750;
};
extern M2C_UNK target_020c94f4;

void UpdateSceneScrollOffset_021ef5f8(struct Data_func_ov024_021ef5f8_arg0 *arg0, s32 arg1) {
    s32 temp_r2;

    if (arg1 != 0) {
        temp_r2 = arg0->field_44748;
        if (temp_r2 >= 0x200000) {
            arg0->field_44748 = temp_r2 - 0x200000;
            arg0->field_4474c -= 0x200000;
            arg0->field_44750 -= 0x200000;
        }
        M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0x100 - ((s32) arg0->field_44748 >> 0xC));
        M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = (s32) (0 - ((s32) arg0->field_44748 >> 0xC));
        return;
    }
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = 0;
}

